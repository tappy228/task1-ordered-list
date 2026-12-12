#include "linked_list.h"

#include <iostream>

void insertSorted(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};

    // Если список пуст или новый элемент должен стать первым.
    if (head == nullptr || value < head->value) {
        newNode->next = head;
        head = newNode;
        return;
    }

    // Ищем место вставки, проходя по списку только один раз.
    Node* current = head;
    while (current->next != nullptr && current->next->value <= value) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

void printList(const Node* head) {
    while (head != nullptr) {
        std::cout << head->value;
        if (head->next != nullptr) {
            std::cout << " -> ";
        }
        head = head->next;
    }
    std::cout << '\n';
}

void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}
