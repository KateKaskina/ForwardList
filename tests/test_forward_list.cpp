#include <gtest/gtest.h>
#include <stdexcept>
#include "My_ForwardList.h"

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// 1. Проверка конструктора по умолчанию и метода empty()
TEST(ForwardListTest, DefaultConstructorCreatesEmptyList) {
    ForwardList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

// 2. Проверка конструктора заполнения
TEST(ForwardListTest, FillConstructorCreatesNElements) {
    ForwardList<int> list(4, 42);
    EXPECT_FALSE(list.empty());

    int count = 0;
    for (int val : list) {
        EXPECT_EQ(val, 42);
        count++;
    }
    EXPECT_EQ(count, 4);

    // Создание списка нулевой длины
    ForwardList<int> empty_list(0, 10);
    EXPECT_TRUE(empty_list.empty());
}

// 3. Проверка конструктора копирования (глубокое копирование)
TEST(ForwardListTest, CopyConstructorMakesDeepCopy) {
    ForwardList<int> list1;
    list1.insert_front(10);
    list1.insert_front(20);

    ForwardList<int> list2(list1);

    // Изменяем первый список — второй не должен измениться
    *list1.begin() = 999;
    EXPECT_EQ(*list2.begin(), 20);
}

// 4. Проверка оператора присваивания и самоприсваивания
TEST(ForwardListTest, AssignmentOperatorWorksCorrectly) {
    ForwardList<int> list1;
    list1.insert_front(1);
    list1.insert_front(2);

    ForwardList<int> list2;
    list2.insert_front(100);

    list2 = list1;
    EXPECT_EQ(*list2.begin(), 2);

    // Самоприсваивание не должно ломать список
    list2 = list2;
    EXPECT_EQ(*list2.begin(), 2);
}

// 5. Проверка вставки в начало (insert_front) и после итератора (insert_after)
TEST(ForwardListTest, InsertFrontAndInsertAfter) {
    ForwardList<int> list;
    auto it1 = list.insert_front(10);      // 10
    auto it2 = list.insert_front(30);      // 30 -> 10
    auto it3 = list.insert_after(it2, 20); // 30 -> 20 -> 10

    EXPECT_EQ(*it1, 10);
    EXPECT_EQ(*it2, 30);
    EXPECT_EQ(*it3, 20);

    auto cur = list.begin();
    EXPECT_EQ(*cur++, 30);
    EXPECT_EQ(*cur++, 20);
    EXPECT_EQ(*cur++, 10);
    EXPECT_EQ(cur, list.end());
}

// 6. Проверка удаления из начала (erase_front) и после итератора (erase_after)
TEST(ForwardListTest, EraseFrontAndEraseAfter) {
    ForwardList<int> list;
    list.insert_front(30);
    list.insert_front(20);
    auto it = list.insert_front(10); // 10 -> 20 -> 30

    // Удаляем 20 (после 10) -> остаётся 10 -> 30
    auto next_it = list.erase_after(it);
    EXPECT_EQ(*next_it, 30);

    // Удаляем 10 (первый элемент) -> остаётся 30
    auto new_head = list.erase_front();
    EXPECT_EQ(*new_head, 30);

    // Удаляем последний оставшийся элемент -> список пуст
    list.erase_front();
    EXPECT_TRUE(list.empty());
}

// 7. Проверка метода clear()
TEST(ForwardListTest, ClearEmptiesList) {
    ForwardList<int> list(5, 7);
    EXPECT_FALSE(list.empty());

    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

// 8. Проверка оператора стрелка (->) у итератора
TEST(ForwardListTest, IteratorArrowOperator) {
    struct Point {
        int x;
        int y;
    };

    ForwardList<Point> list;
    list.insert_front({ 3, 4 });

    auto it = list.begin();
    EXPECT_EQ(it->x, 3);
    EXPECT_EQ(it->y, 4);
}

// 9. Проверка всех исключений std::out_of_range
TEST(ForwardListTest, ThrowsOutOfRangeOnInvalidOperations) {
    ForwardList<int> empty_list;

    // Операции с пустым списком
    EXPECT_THROW(empty_list.erase_front(), std::out_of_range);
    EXPECT_THROW(empty_list.insert_after(empty_list.end(), 5), std::out_of_range);
    EXPECT_THROW(empty_list.erase_after(empty_list.end()), std::out_of_range);

    // Операции с итератором конца списка end()
    auto end_it = empty_list.end();
    EXPECT_THROW(*end_it, std::out_of_range);
    EXPECT_THROW(end_it.operator->(), std::out_of_range);
    EXPECT_THROW(++end_it, std::out_of_range);
    EXPECT_THROW(end_it++, std::out_of_range);

    // Попытка удалить элемент после последнего элемента списка
    ForwardList<int> single_list;
    auto first_it = single_list.insert_front(1);
    EXPECT_THROW(single_list.erase_after(first_it), std::out_of_range);
}

// Вспомогательная функция для удобной проверки содержимого списка
template <typename T>
std::vector<T> toVector(const ForwardList<T>& list) {
    std::vector<T> result;
    for (auto it = list.begin(); it != list.end(); ++it) {
        result.push_back(*it);
    }
    return result;
}

// 1. Стандартное слияние двух непустых отсортированных списков
TEST(ForwardListMergeTest, StandardMerge) {
    ForwardList<int> list1;
    list1.insert_front(5);
    list1.insert_front(3);
    list1.insert_front(1); // [1, 3, 5]

    ForwardList<int> list2;
    list2.insert_front(6);
    list2.insert_front(4);
    list2.insert_front(2); // [2, 4, 6]

    list1.merge(list2);

    std::vector<int> expected = { 1, 2, 3, 4, 5, 6 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_TRUE(list2.empty()); // Второй список должен стать пустым
}

// 2. Слияние списков разной длины (проверка прицепления остатка/хвоста)
TEST(ForwardListMergeTest, DifferentLengths) {
    ForwardList<int> list1;
    list1.insert_front(2);
    list1.insert_front(1); // [1, 2]

    ForwardList<int> list2;
    list2.insert_front(10);
    list2.insert_front(8);
    list2.insert_front(6);
    list2.insert_front(4); // [4, 6, 8, 10]

    list1.merge(list2);

    std::vector<int> expected = { 1, 2, 4, 6, 8, 10 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_TRUE(list2.empty());
}

// 3. Первый список пустой, второй непустой
TEST(ForwardListMergeTest, FirstListEmpty) {
    ForwardList<int> list1; // []

    ForwardList<int> list2;
    list2.insert_front(30);
    list2.insert_front(20);
    list2.insert_front(10); // [10, 20, 30]

    list1.merge(list2);

    std::vector<int> expected = { 10, 20, 30 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_TRUE(list2.empty());
}

// 4. Первый список непустой, второй пустой
TEST(ForwardListMergeTest, SecondListEmpty) {
    ForwardList<int> list1;
    list1.insert_front(30);
    list1.insert_front(20);
    list1.insert_front(10); // [10, 20, 30]

    ForwardList<int> list2; // []

    list1.merge(list2);

    std::vector<int> expected = { 10, 20, 30 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_TRUE(list2.empty());
}

// 5. Оба списка пустые
TEST(ForwardListMergeTest, BothListsEmpty) {
    ForwardList<int> list1;
    ForwardList<int> list2;

    list1.merge(list2);

    EXPECT_TRUE(list1.empty());
    EXPECT_TRUE(list2.empty());
}

// 6. Слияние списков с одинаковыми элементами (дубликатами)
TEST(ForwardListMergeTest, WithDuplicates) {
    ForwardList<int> list1;
    list1.insert_front(4);
    list1.insert_front(2);
    list1.insert_front(2); // [2, 2, 4]

    ForwardList<int> list2;
    list2.insert_front(4);
    list2.insert_front(3);
    list2.insert_front(2); // [2, 3, 4]

    list1.merge(list2);

    std::vector<int> expected = { 2, 2, 2, 3, 4, 4 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_TRUE(list2.empty());
}

// 7. Защита от слияния списка с самим собой
TEST(ForwardListMergeTest, SelfMerge) {
    ForwardList<int> list1;
    list1.insert_front(3);
    list1.insert_front(2);
    list1.insert_front(1); // [1, 2, 3]

    list1.merge(list1);

    std::vector<int> expected = { 1, 2, 3 };
    EXPECT_EQ(toVector(list1), expected);
    EXPECT_FALSE(list1.empty());
}
