#include "linked_list.h"
#include <iostream>
#include <stdexcept>

List::List() {
    head = nullptr;
}

const Node* List::getHead() const {
    return head;
}

List::~List() {
    clear();
}

void List::insert_front(int value) {
    head = new Node{value, head};
}

void List::erase_front() {
    if (!head) return;
    Node* old = head;
    head = head->next;
    delete old;
}

List::iterator List::insert_after(iterator pos, int value) {
    Node* prev = pos.current;
    if (!prev) throw std::out_of_range("Нет узла");
    Node* node = new Node{value, prev->next};
    prev->next = node;
    return iterator(node);
}

List::iterator List::erase_after(iterator pos) {
    Node* prev = pos.current;
    if (!prev || !prev->next)
        throw std::out_of_range("Нет следующего узла");
    Node* old = prev->next;
    prev->next = old->next;
    delete old;
    return iterator(prev->next);
}

void List::clear() {
    while (head) erase_front();
}

// Заполняем пустой список из строки. tail нужен только при вводе.
bool List::readSorted(std::istream& input) {
    if (head != nullptr) {
        return false;
    }
    Node* tail = nullptr;
    input >> std::ws;
    while (!input.eof()) {
        int value;
        if (!(input >> value)) {
            return false;
        }
        if (tail != nullptr && value < tail->value) {
            return false;
        }
        Node* node = new Node{value, nullptr};
        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        input >> std::ws;
    }
    return true;
}

void List::insertSorted(int value) {
    if (!head || value < head->value) {
        insert_front(value);
        return;
    }

    auto prev = begin();
    auto next = prev;
    ++next;
    while (next != end() && *next <= value) {
        prev = next;
        ++next;
    }
    insert_after(prev, value);
}

void List::print() const {
    const Node* current = head;
    while (current != nullptr) {
        std::cout << current->value;
        if (current->next != nullptr) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << '\n';
}
