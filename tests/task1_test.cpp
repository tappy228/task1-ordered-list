#include "linked_list.h"

#include <gtest/gtest.h>

#include <vector>

namespace {

Node* makeList(const std::vector<int>& values) {
    Node* head = nullptr;
    Node* tail = nullptr;

    for (int value : values) {
        Node* newNode = new Node{value, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
    }

    return head;
}

std::vector<int> listValues(const Node* head) {
    std::vector<int> values;
    while (head != nullptr) {
        values.push_back(head->value);
        head = head->next;
    }
    return values;
}

}  // Анонимное пространство имён

TEST(InsertSortedTest, InsertsIntoEmptyList) {
    Node* head = nullptr;

    insertSorted(head, 5);

    ASSERT_NE(head, nullptr);
    EXPECT_EQ(head->value, 5);
    EXPECT_EQ(head->next, nullptr);
    deleteList(head);
}

TEST(InsertSortedTest, InsertsAtBeginning) {
    Node* head = makeList({2, 4, 6});

    insertSorted(head, 1);

    EXPECT_EQ(listValues(head), (std::vector<int>{1, 2, 4, 6}));
    deleteList(head);
}

TEST(InsertSortedTest, InsertsInMiddle) {
    Node* head = makeList({1, 3, 5, 7});

    insertSorted(head, 4);

    EXPECT_EQ(listValues(head), (std::vector<int>{1, 3, 4, 5, 7}));
    deleteList(head);
}

TEST(InsertSortedTest, InsertsAtEnd) {
    Node* head = makeList({1, 3, 5});

    insertSorted(head, 8);

    EXPECT_EQ(listValues(head), (std::vector<int>{1, 3, 5, 8}));
    deleteList(head);
}

TEST(InsertSortedTest, KeepsExistingEqualNodesBeforeNewNode) {
    Node* head = makeList({2, 4, 4, 6});
    Node* firstEqual = head->next;
    Node* secondEqual = firstEqual->next;

    insertSorted(head, 4);

    EXPECT_EQ(head->next, firstEqual);
    EXPECT_EQ(firstEqual->next, secondEqual);
    EXPECT_EQ(listValues(head), (std::vector<int>{2, 4, 4, 4, 6}));
    deleteList(head);
}
