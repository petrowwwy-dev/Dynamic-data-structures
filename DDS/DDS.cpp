#include <iostream>
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

int main() {
    // 1. Створюємо однозв'язний список для цілих чисел
    SinglyLinkedList<int> list1;

    list1.push_back(10);
    list1.push_back(20);
    list1.push_front(5);

    std::cout << "Singly List: " << list1 << std::endl; // Має вивести [ 5 10 20 ]

    // 2. Створюємо двозв'язний список
    DoublyLinkedList<int> list2;

    list2.push_back(100);
    list2.push_back(200);
    list2.push_front(50);

    std::cout << "Doubly List: " << list2 << std::endl; // Має вивести [ 50 100 200 ]

    // 3. Перевіримо доступ за індексом
    std::cout << "Second element in list1: " << list1[1] << std::endl;

    return 0;
}