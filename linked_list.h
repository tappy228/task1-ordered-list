#pragma once
#include <iosfwd>
#include <iterator>

struct Node {
    int value;
    Node* next;
};

class List {
private:
    Node* head;

public:
    class iterator {
        friend class List;
        Node* current = nullptr;
        explicit iterator(Node* node) : current(node) {}

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = int*;
        using reference = int&;

        iterator() = default;
        int& operator*() const { return current->value; }
        int* operator->() const { return &current->value; }
        iterator& operator++() {
            current = current->next;
            return *this;
        }
        iterator operator++(int) {
            iterator old = *this;
            ++(*this);
            return old;
        }
        bool operator==(const iterator&) const = default;
    };

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }

    // pos должен указывать на живой узел этого списка.
    iterator insert_after(iterator pos, int value);
    iterator erase_after(iterator pos);
    void insert_front(int value);
    void erase_front();

    List(); // создаём пустой список
    ~List(); // освобождаем память при уничтожении списка

    // Иначе оба списка будут удалять одни и те же узлы
    List(const List&) = delete; // конструктор копирования
    List& operator=(const List&) = delete; // запрещаем присваивание копии

    const Node* getHead() const; // возвращаем адрес первого узла
    bool readSorted(std::istream& input); // читаем числа и проверяем порядок
    void insertSorted(int value); // вставляем число на своё место
    void print() const; // выводим список
    void clear(); // удаляем все узлы
};
