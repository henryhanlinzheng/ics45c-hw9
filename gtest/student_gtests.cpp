// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for SetList. It is graded: the autograder runs it against a correct
// SetList and against several with one bug each. A test is worth something only when it passes
// on the correct SetList and fails on a broken one, so a test that always fails (or that tests
// nothing) earns nothing.
//
// Two examples are given. Add tests of your own for contains, for inserting a value twice, for
// what insert returns, for iterating, and for a SetList of something other than int.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>

#include "set_list.hpp"

TEST(SetListTests, NewSetContainsNothing) {
    SetList<int> s;
    EXPECT_FALSE(s.contains(1));
}

TEST(SetListTests, InsertedValuesAreFound) {
    SetList<int> s;
    s.insert(4);
    EXPECT_TRUE(s.contains(4));
}

// ADD YOUR TESTS HERE:
TEST(SetListTests, EmptySetBeginEqualsEnd) {
    SetList<int> s;
    EXPECT_EQ(s.begin(), s.end());
}

TEST(SetListTests, ContainsFirstAndLastInserted) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    EXPECT_TRUE(s.contains(1));
    EXPECT_TRUE(s.contains(3));
    EXPECT_FALSE(s.contains(4));
}

TEST(SetListTests, DuplicateInsertKeepsOneCopy) {
    SetList<int> s;
    s.insert(7);
    s.insert(7);
    EXPECT_EQ(std::ranges::distance(s), 1);
}

TEST(SetListTests, InsertNewValueReturnsBeginAtFront) {
    SetList<int> s;
    s.insert(1);
    auto it = s.insert(2);
    ASSERT_EQ(it, s.begin());
    EXPECT_EQ(*it, 2);
}

TEST(SetListTests, RangeConstructorKeepsEveryElement) {
    SetList<int> s{std::views::iota(0, 5)};
    EXPECT_EQ(std::ranges::distance(s), 5);
    EXPECT_TRUE(s.contains(0));
    EXPECT_TRUE(s.contains(4));
}

TEST(SetListTests, IterationVisitsEachValueOnce) {
    SetList<int> s;
    s.insert(3);
    s.insert(1);
    s.insert(2);
    s.insert(1);
    std::vector<int> seen(s.begin(), s.end());
    std::ranges::sort(seen);
    EXPECT_EQ(seen, (std::vector<int>{1, 2, 3}));
}

TEST(SetListTests, PostIncrementReturnsOldPosition) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    auto it = s.begin();
    auto old = it++;
    EXPECT_EQ(old, s.begin());
    ASSERT_NE(it, s.end());
    EXPECT_NE(it, old);
    EXPECT_EQ(++it, s.end());
}

TEST(SetListTests, StringSet) {
    SetList<std::string> s;
    s.insert("the");
    s.insert("and");
    s.insert("the");
    EXPECT_TRUE(s.contains("the"));
    EXPECT_TRUE(s.contains("and"));
    EXPECT_FALSE(s.contains("The"));
    EXPECT_EQ(std::ranges::distance(s), 2);
    EXPECT_EQ(*s.begin(), "and");
}

TEST(SetListTests, RangeConstructorSkipsDuplicates) {
    std::vector<int> values{5, 3, 5, 3, 5};
    SetList<int> s{values};
    EXPECT_EQ(std::ranges::distance(s), 2);
    EXPECT_TRUE(s.contains(5));
    EXPECT_TRUE(s.contains(3));
}

TEST(SetListTests, ArrowReachesElementMembers) {
    SetList<std::string> s;
    s.insert("longer");
    s.insert("ab");
    auto it = s.begin();
    EXPECT_EQ(it->size(), 2u);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(it->size(), 6u);
}