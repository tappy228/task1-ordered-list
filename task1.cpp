#include "linked_list.h"

#include <iostream>

int main() {
    Node* head = nullptr;
    int count;

    // Количество нужно только для чтения исходного списка.
    std::cout << "Введите количество элементов списка: ";
    if (!(std::cin >> count) || count < 0) {
        return 0;
    }

    // Список формируется в том же порядке, в котором введены значения.
    std::cout << "Введите элементы списка по возрастанию: ";
    Node* tail = nullptr;
    for (int i = 0; i < count; ++i) {
        int value;
        if (!(std::cin >> value)) {
            // При ошибке ввода удаляем уже созданные узлы.
            deleteList(head);
            return 0;
        }

        Node* newNode = new Node{value, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            // Добавляем узел в конец, используя указатель tail.
            tail->next = newNode;
        }
        tail = newNode;
    }

    int value;
    std::cout << "Введите элемент для вставки: ";
    if (std::cin >> value) {
        // Вставляем новое значение с сохранением сортировки списка.
        insertSorted(head, value);
        std::cout << "Результат: ";
        printList(head);
    }

    // Освобождаем память перед завершением программы.
    deleteList(head);
    return 0;
}
