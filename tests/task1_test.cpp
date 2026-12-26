#include "linked_list.h"

#include <gtest/gtest.h>

#include <vector>

std::vector<int> listValues(const Node* head) {
    std::vector<int> values;
    while (head != nullptr) {
        values.push_back(head->value);
        head = head->next;
    }
    return values;
}

TEST(InsertSortedTest, InsertsIntoEmptyList) {
    List list;

    list.insertSorted(5);

    ASSERT_NE(list.getHead(), nullptr);
    EXPECT_EQ(list.getHead()->value, 5);
    EXPECT_EQ(list.getHead()->next, nullptr);
}

TEST(InsertSortedTest, InsertsAtBeginning) {
    List list;
    for (int value : {2, 4, 6}) list.insertSorted(value);

    list.insertSorted(1);

    EXPECT_EQ(listValues(list.getHead()), (std::vector<int>{1, 2, 4, 6}));
}

TEST(InsertSortedTest, InsertsInMiddle) {
    List list;
    for (int value : {1, 3, 5, 7}) list.insertSorted(value);

    list.insertSorted(4);

    EXPECT_EQ(listValues(list.getHead()), (std::vector<int>{1, 3, 4, 5, 7}));
}

TEST(InsertSortedTest, InsertsAtEnd) {
    List list;
    for (int value : {1, 3, 5}) list.insertSorted(value);

    list.insertSorted(8);

    EXPECT_EQ(listValues(list.getHead()), (std::vector<int>{1, 3, 5, 8}));
}

TEST(InsertSortedTest, KeepsExistingEqualNodesBeforeNewNode) {
    List list;
    for (int value : {2, 4, 4, 6}) list.insertSorted(value);
    const Node* firstEqual = list.getHead()->next;
    const Node* secondEqual = firstEqual->next;

    list.insertSorted(4);

    EXPECT_EQ(list.getHead()->next, firstEqual);
    EXPECT_EQ(firstEqual->next, secondEqual);
    EXPECT_EQ(listValues(list.getHead()), (std::vector<int>{2, 4, 4, 4, 6}));
}

TEST(DeleteListTest, ClearsHead) {
    List list;
    for (int value : {1, 2, 3}) list.insertSorted(value);
    list.clear();
    EXPECT_EQ(list.getHead(), nullptr);
}

TEST(DeleteListTest, EmptyList) {
    List list;
    list.clear();
    EXPECT_EQ(list.getHead(), nullptr);
}

TEST(PrintListTest, PrintsArrowsBetweenNumbers) {
    List list;
    for (int value : {2, 5, 8}) list.insertSorted(value);
    testing::internal::CaptureStdout();
    list.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "2 -> 5 -> 8\n");
}

static_assert(std::forward_iterator<List::iterator>);

TEST(ListTest, ModifiersAndIterator) {
    List list;
    list.erase_front();
    EXPECT_EQ(list.begin(), list.end());
    list.insert_front(7);
    list.insert_front(2);
    auto five = list.insert_after(list.begin(), 5);
    EXPECT_EQ(*five, 5);
    auto it = list.begin();
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(it, five);
    EXPECT_EQ(*++it, 7);
    EXPECT_EQ(list.erase_after(list.begin()), it);
    EXPECT_EQ(list.erase_after(list.begin()), list.end());
    EXPECT_THROW(list.erase_after(list.begin()), std::out_of_range);
    EXPECT_THROW(list.insert_after(list.end(), 1), std::out_of_range);
    list.erase_front();
    EXPECT_EQ(list.begin(), list.end());
}
