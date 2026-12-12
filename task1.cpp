#include "linked_list.h"

#include <iostream>

int main() {
    Node* head = nullptr;
    int count;

    std::cout << "Введите количество элементов списка: ";
    if (!(std::cin >> count) || count < 0) {
        return 0;
    }

    std::cout << "Введите элементы списка по возрастанию: ";
    Node* tail = nullptr;
    for (int i = 0; i < count; ++i) {
        int value;
        if (!(std::cin >> value)) {
            deleteList(head);
            return 0;
        }

        Node* newNode = new Node{value, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
    }

    int value;
    std::cout << "Введите элемент для вставки: ";
    if (std::cin >> value) {
        insertSorted(head, value);
        std::cout << "Результат: ";
        printList(head);
    }

    deleteList(head);
    return 0;
}
