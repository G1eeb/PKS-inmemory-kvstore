#include <gtest/gtest.h>
#include "Parser.h"

// ── Имя команды ───────────────────────────────────────────────────────────────

TEST(ParserParse, EmptyStringGivesEmptyName) {
    auto cmd = Parser::parse("");
    EXPECT_TRUE(cmd.name.empty());
    EXPECT_TRUE(cmd.args.empty());
}

TEST(ParserParse, OnlySpacesGivesEmptyName) {
    auto cmd = Parser::parse("   ");
    EXPECT_TRUE(cmd.name.empty());
}

TEST(ParserParse, CommandNameUppercased) {
    auto cmd = Parser::parse("set key val");
    EXPECT_EQ(cmd.name, "SET");
}

TEST(ParserParse, MixedCaseNameUppercased) {
    auto cmd = Parser::parse("gEt mykey");
    EXPECT_EQ(cmd.name, "GET");
}

TEST(ParserParse, AlreadyUppercaseNameUnchanged) {
    auto cmd = Parser::parse("DEL mykey");
    EXPECT_EQ(cmd.name, "DEL");
}

TEST(ParserParse, BeginCommandNoArgs) {
    auto cmd = Parser::parse("BEGIN");
    EXPECT_EQ(cmd.name, "BEGIN");
    EXPECT_TRUE(cmd.args.empty());
}

TEST(ParserParse, ExitCommandNoArgs) {
    auto cmd = Parser::parse("EXIT");
    EXPECT_EQ(cmd.name, "EXIT");
    EXPECT_TRUE(cmd.args.empty());
}

// ── Аргументы ─────────────────────────────────────────────────────────────────

TEST(ParserParse, GetCommandOneArg) {
    auto cmd = Parser::parse("GET mykey");
    EXPECT_EQ(cmd.name, "GET");
    ASSERT_EQ(cmd.args.size(), 1u);
    EXPECT_EQ(cmd.args[0], "mykey");
}

TEST(ParserParse, DelCommandOneArg) {
    auto cmd = Parser::parse("DEL somekey");
    ASSERT_EQ(cmd.args.size(), 1u);
    EXPECT_EQ(cmd.args[0], "somekey");
}

TEST(ParserParse, SetCommandTwoArgs) {
    auto cmd = Parser::parse("SET mykey myvalue");
    EXPECT_EQ(cmd.name, "SET");
    ASSERT_EQ(cmd.args.size(), 2u);
    EXPECT_EQ(cmd.args[0], "mykey");
    EXPECT_EQ(cmd.args[1], "myvalue");
}

TEST(ParserParse, ArgsNotUppercased) {
    auto cmd = Parser::parse("SET Key Value");
    EXPECT_EQ(cmd.args[0], "Key");
    EXPECT_EQ(cmd.args[1], "Value");
}

TEST(ParserParse, NumericArgPreserved) {
    auto cmd = Parser::parse("SET counter 42");
    ASSERT_EQ(cmd.args.size(), 2u);
    EXPECT_EQ(cmd.args[1], "42");
}

TEST(ParserParse, ExtraArgsCollected) {
    auto cmd = Parser::parse("SET a b c d");
    EXPECT_EQ(cmd.name, "SET");
    EXPECT_EQ(cmd.args.size(), 4u);
}

TEST(ParserParse, ExistsCommandOneArg) {
    auto cmd = Parser::parse("EXISTS testkey");
    EXPECT_EQ(cmd.name, "EXISTS");
    ASSERT_EQ(cmd.args.size(), 1u);
    EXPECT_EQ(cmd.args[0], "testkey");
}

TEST(ParserParse, CommitCommandNoArgs) {
    auto cmd = Parser::parse("COMMIT");
    EXPECT_EQ(cmd.name, "COMMIT");
    EXPECT_TRUE(cmd.args.empty());
}

TEST(ParserParse, RollbackCommandNoArgs) {
    auto cmd = Parser::parse("ROLLBACK");
    EXPECT_EQ(cmd.name, "ROLLBACK");
    EXPECT_TRUE(cmd.args.empty());
}
