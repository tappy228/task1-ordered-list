#ifndef LINKED_LIST_H
#define LINKED_LIST_H

// Узел хранит значение и указатель на следующий элемент списка.
struct Node {
    int value;
    Node* next;
};

// Вставляет значение в список, упорядоченный по возрастанию.
// При равных значениях новый элемент ставится после существующих.
void insertSorted(Node*& head, int value);

// Печатает значения списка через стрелку.
void printList(const Node* head);

// Освобождает память всех узлов и обнуляет указатель на начало списка.
void deleteList(Node*& head);

#endif
