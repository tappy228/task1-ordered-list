#ifndef LINKED_LIST_H
#define LINKED_LIST_H

struct Node {
    int value;
    Node* next;
};

// Вставляет значение в список, упорядоченный по возрастанию.
// При равных значениях новый элемент ставится после существующих.
void insertSorted(Node*& head, int value);
void printList(const Node* head);
void deleteList(Node*& head);

#endif
