#include <iostream>

struct Node {
    int value;
    Node* next;
};

// Вставляет значение в список, упорядоченный по возрастанию.
// При равных значениях новый элемент ставится после уже существующих.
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

// Вспомогательная функция для проверки примера из консоли.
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
