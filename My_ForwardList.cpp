#include <iostream>
#include "My_ForwardList.h"

int main() {
    // Проверка конструктора заполнения: 3 элемента со значением 7
    ForwardList<int> list1(3, 7);

    // Проверка копирования и присваивания
    ForwardList<int> list2;
    list2 = list1;

    // Добавление в начало и середину
    auto it = list2.insert_front(1); // список: 1 -> 7 -> 7 -> 7
    list2.insert_after(it, 2);       // список: 1 -> 2 -> 7 -> 7 -> 7

    // Удаление
    list2.erase_after(it);           // удалится 2, список: 1 -> 7 -> 7 -> 7
    list2.erase_front();             // удалится 1, список: 7 -> 7 -> 7

    // Вывод через итераторы
    for (const auto& val : list2) {
        std::cout << val << " ";
    }
    std::cout << "\n";

    ForwardList<int> list3;
    list1.insert_front(5);
    list1.insert_front(3);
    list1.insert_front(1); // [1, 3, 5]

    ForwardList<int> list4;
    list2.insert_front(6);
    list2.insert_front(4);
    list2.insert_front(2); // [2, 4, 6]

    list3.merge(list4);
    // Теперь list1:, list2 пуст
}