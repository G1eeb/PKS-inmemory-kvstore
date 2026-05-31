#include <gtest/gtest.h>
#include "Transaction.h"
#include "Storage.h"
#include "Commands.h"

// ── isActive ─────────────────────────────────────────────────────────────────

TEST(TransactionIsActive, FalseByDefault) {
    Transaction t;
    EXPECT_FALSE(t.isActive());
}

TEST(TransactionIsActive, TrueAfterBegin) {
    Transaction t;
    t.begin();
    EXPECT_TRUE(t.isActive());
}

TEST(TransactionIsActive, FalseAfterCommit) {
    Transaction t;
    Storage s;
    t.begin();
    t.executeAll(s);
    EXPECT_FALSE(t.isActive());
}

TEST(TransactionIsActive, FalseAfterRollback) {
    Transaction t;
    t.begin();
    t.rollback();
    EXPECT_FALSE(t.isActive());
}

TEST(TransactionIsActive, CanBeginAgainAfterCommit) {
    Transaction t;
    Storage s;
    t.begin();
    t.executeAll(s);
    t.begin();
    EXPECT_TRUE(t.isActive());
}

TEST(TransactionIsActive, CanBeginAgainAfterRollback) {
    Transaction t;
    t.begin();
    t.rollback();
    t.begin();
    EXPECT_TRUE(t.isActive());
}

// ── begin ─────────────────────────────────────────────────────────────────────

TEST(TransactionBegin, ActivatesTransaction) {
    Transaction t;
    t.begin();
    EXPECT_TRUE(t.isActive());
}

TEST(TransactionBegin, ClearsQueueFromPreviousRollback) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "v"));
    t.rollback();
    t.begin();
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "(nil)");
}

// ── executeAll ────────────────────────────────────────────────────────────────

TEST(TransactionExecuteAll, ReturnsOK) {
    Transaction t;
    Storage s;
    t.begin();
    EXPECT_EQ(t.executeAll(s), "OK");
}

TEST(TransactionExecuteAll, AppliesSingleSetCommand) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("x", "42"));
    t.executeAll(s);
    EXPECT_EQ(s.get("x"), "42");
}

TEST(TransactionExecuteAll, AppliesMultipleCommands) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("a", "1"));
    t.enqueue(std::make_unique<SetCommand>("b", "2"));
    t.enqueue(std::make_unique<SetCommand>("c", "3"));
    t.executeAll(s);
    EXPECT_EQ(s.get("a"), "1");
    EXPECT_EQ(s.get("b"), "2");
    EXPECT_EQ(s.get("c"), "3");
}

TEST(TransactionExecuteAll, AppliesDelCommand) {
    Storage s;
    s.set("k", "v");
    Transaction t;
    t.begin();
    t.enqueue(std::make_unique<DelCommand>("k"));
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "(nil)");
}

TEST(TransactionExecuteAll, DeactivatesAfterExecute) {
    Transaction t;
    Storage s;
    t.begin();
    t.executeAll(s);
    EXPECT_FALSE(t.isActive());
}

TEST(TransactionExecuteAll, CommandsInOrder) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "first"));
    t.enqueue(std::make_unique<SetCommand>("k", "second"));
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "second");
}

TEST(TransactionExecuteAll, EmptyTransactionDoesNothing) {
    Transaction t;
    Storage s;
    s.set("k", "v");
    t.begin();
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "v");
}

// ── rollback ──────────────────────────────────────────────────────────────────

TEST(TransactionRollback, DoesNotApplyCommands) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "v"));
    t.rollback();
    EXPECT_EQ(s.get("k"), "(nil)");
}

TEST(TransactionRollback, DeactivatesTransaction) {
    Transaction t;
    t.begin();
    t.rollback();
    EXPECT_FALSE(t.isActive());
}

TEST(TransactionRollback, DoesNotAffectExistingData) {
    Storage s;
    s.set("existing", "data");
    Transaction t;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("new", "value"));
    t.rollback();
    EXPECT_EQ(s.get("existing"), "data");
    EXPECT_EQ(s.get("new"), "(nil)");
}

TEST(TransactionRollback, MultipleCommandsAllDiscarded) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("a", "1"));
    t.enqueue(std::make_unique<SetCommand>("b", "2"));
    t.enqueue(std::make_unique<SetCommand>("c", "3"));
    t.rollback();
    EXPECT_EQ(s.get("a"), "(nil)");
    EXPECT_EQ(s.get("b"), "(nil)");
    EXPECT_EQ(s.get("c"), "(nil)");
}

TEST(TransactionRollback, CanCommitAfterRollback) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "first"));
    t.rollback();
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "second"));
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "second");
}

// ── enqueue ───────────────────────────────────────────────────────────────────

TEST(TransactionEnqueue, CommandNotAppliedUntilCommit) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "v"));
    EXPECT_EQ(s.get("k"), "(nil)");
}

TEST(TransactionEnqueue, CommandAppliedAfterCommit) {
    Transaction t;
    Storage s;
    t.begin();
    t.enqueue(std::make_unique<SetCommand>("k", "v"));
    t.executeAll(s);
    EXPECT_EQ(s.get("k"), "v");
}

TEST(TransactionEnqueue, ExistsCommandQueued) {
    Transaction t;
    Storage s;
    s.set("k", "v");
    t.begin();
    t.enqueue(std::make_unique<ExistsCommand>("k"));
    t.executeAll(s);
    EXPECT_EQ(s.exists("k"), "1");
}
