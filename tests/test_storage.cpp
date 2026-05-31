#include <gtest/gtest.h>
#include "Storage.h"

// ── SET ──────────────────────────────────────────────────────────────────────

TEST(StorageSet, ReturnsOK) {
    Storage s;
    EXPECT_EQ(s.set("key", "value"), "OK");
}

TEST(StorageSet, ValueCanBeRetrievedAfterSet) {
    Storage s;
    s.set("name", "Alice");
    EXPECT_EQ(s.get("name"), "Alice");
}

TEST(StorageSet, OverwritesExistingKey) {
    Storage s;
    s.set("k", "old");
    s.set("k", "new");
    EXPECT_EQ(s.get("k"), "new");
}

TEST(StorageSet, EmptyValueAllowed) {
    Storage s;
    EXPECT_EQ(s.set("k", ""), "OK");
    EXPECT_EQ(s.get("k"), "");
}

TEST(StorageSet, MultipleIndependentKeys) {
    Storage s;
    s.set("a", "1");
    s.set("b", "2");
    s.set("c", "3");
    EXPECT_EQ(s.get("a"), "1");
    EXPECT_EQ(s.get("b"), "2");
    EXPECT_EQ(s.get("c"), "3");
}

TEST(StorageSet, OverwriteDoesNotAffectOtherKeys) {
    Storage s;
    s.set("a", "1");
    s.set("b", "2");
    s.set("a", "99");
    EXPECT_EQ(s.get("b"), "2");
}

TEST(StorageSet, NumericStringValue) {
    Storage s;
    s.set("count", "42");
    EXPECT_EQ(s.get("count"), "42");
}

// ── GET ──────────────────────────────────────────────────────────────────────

TEST(StorageGet, ReturnsValueForExistingKey) {
    Storage s;
    s.set("city", "Moscow");
    EXPECT_EQ(s.get("city"), "Moscow");
}

TEST(StorageGet, ReturnsNilForMissingKey) {
    Storage s;
    EXPECT_EQ(s.get("missing"), "(nil)");
}

TEST(StorageGet, ReturnsNilOnEmptyStorage) {
    Storage s;
    EXPECT_EQ(s.get("anything"), "(nil)");
}

TEST(StorageGet, ReturnsNilAfterDelete) {
    Storage s;
    s.set("k", "v");
    s.del("k");
    EXPECT_EQ(s.get("k"), "(nil)");
}

TEST(StorageGet, ReturnsLatestValueAfterOverwrite) {
    Storage s;
    s.set("k", "v1");
    s.set("k", "v2");
    s.set("k", "v3");
    EXPECT_EQ(s.get("k"), "v3");
}

TEST(StorageGet, ReturnsEmptyStringIfSetToEmpty) {
    Storage s;
    s.set("k", "");
    EXPECT_EQ(s.get("k"), "");
}

TEST(StorageGet, DifferentKeysReturnCorrectValues) {
    Storage s;
    s.set("x", "10");
    s.set("y", "20");
    EXPECT_EQ(s.get("x"), "10");
    EXPECT_EQ(s.get("y"), "20");
}

// ── DEL ──────────────────────────────────────────────────────────────────────

TEST(StorageDel, ReturnsOneForExistingKey) {
    Storage s;
    s.set("k", "v");
    EXPECT_EQ(s.del("k"), "1");
}

TEST(StorageDel, ReturnsZeroForMissingKey) {
    Storage s;
    EXPECT_EQ(s.del("missing"), "0");
}

TEST(StorageDel, KeyGoneAfterDelete) {
    Storage s;
    s.set("k", "v");
    s.del("k");
    EXPECT_EQ(s.get("k"), "(nil)");
}

TEST(StorageDel, SecondDeleteReturnsZero) {
    Storage s;
    s.set("k", "v");
    s.del("k");
    EXPECT_EQ(s.del("k"), "0");
}

TEST(StorageDel, DeleteOneOfMultipleKeys) {
    Storage s;
    s.set("a", "1");
    s.set("b", "2");
    s.del("a");
    EXPECT_EQ(s.get("a"), "(nil)");
    EXPECT_EQ(s.get("b"), "2");
}

TEST(StorageDel, ReturnsZeroOnEmptyStorage) {
    Storage s;
    EXPECT_EQ(s.del("k"), "0");
}

TEST(StorageDel, CanSetAfterDelete) {
    Storage s;
    s.set("k", "old");
    s.del("k");
    s.set("k", "new");
    EXPECT_EQ(s.get("k"), "new");
}

// ── EXISTS ────────────────────────────────────────────────────────────────────

TEST(StorageExists, ReturnsOneForExistingKey) {
    Storage s;
    s.set("k", "v");
    EXPECT_EQ(s.exists("k"), "1");
}

TEST(StorageExists, ReturnsZeroForMissingKey) {
    Storage s;
    EXPECT_EQ(s.exists("missing"), "0");
}

TEST(StorageExists, ReturnsZeroOnEmptyStorage) {
    Storage s;
    EXPECT_EQ(s.exists("k"), "0");
}

TEST(StorageExists, ReturnsZeroAfterDelete) {
    Storage s;
    s.set("k", "v");
    s.del("k");
    EXPECT_EQ(s.exists("k"), "0");
}

TEST(StorageExists, ReturnsOneAfterSet) {
    Storage s;
    EXPECT_EQ(s.exists("k"), "0");
    s.set("k", "v");
    EXPECT_EQ(s.exists("k"), "1");
}

TEST(StorageExists, ReturnsOneEvenForEmptyValue) {
    Storage s;
    s.set("k", "");
    EXPECT_EQ(s.exists("k"), "1");
}

TEST(StorageExists, IndependentForDifferentKeys) {
    Storage s;
    s.set("a", "1");
    EXPECT_EQ(s.exists("a"), "1");
    EXPECT_EQ(s.exists("b"), "0");
}
