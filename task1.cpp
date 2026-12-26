#include "linked_list.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    List list;
    std::cout << "Введите упорядоченный список через пробел:\n";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 1;
    }

    std::istringstream input(line);
    if (!list.readSorted(input)) {
        std::cerr << "Нужны целые числа в порядке неубывания.\n";
        return 1;
    }

    std::cout << "Введите элемент для вставки: ";
    int value;
    if (!(std::cin >> value)) {
        std::cerr << "Ожидалось целое число.\n";
        return 1;
    }

    list.insertSorted(value);
    std::cout << "Результат: ";
    list.print();
}
