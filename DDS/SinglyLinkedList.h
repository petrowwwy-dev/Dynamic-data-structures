#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>
#include <memory>

template <typename T>
class SinglyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    size_t list_size;

public:
    SinglyLinkedList() : head(nullptr), list_size(0) {}

    size_t size() const { return list_size; }

    bool empty() const { return head == nullptr; }

    void push_front(const T& val) {
        auto newNode = std::make_shared<Node<T>>(val);
        newNode->next = head;
        head = newNode;
        list_size++;
    }

    void push_back(const T& val) {
        auto newNode = std::make_shared<Node<T>>(val);
        if (empty()) {
            head = newNode;
        }
        else {
            auto curr = head;
            while (curr->next) {
                curr = curr->next;
            }
            curr->next = newNode;
        }
        list_size++;
    }

    void pop_front() {
        if (empty()) throw std::underflow_error("Список порожній!");
        head = head->next;
        list_size--;
    }

    void pop_back() {
        if (empty()) throw std::underflow_error("Список порожній!");
        if (list_size == 1) {
            head = nullptr;
        }
        else {
            auto curr = head;
            while (curr->next->next) {
                curr = curr->next;
            }
            curr->next = nullptr;
        }
        list_size--;
    }

    T& operator[](size_t index) {
        if (index >= list_size) throw std::out_of_range("Індекс поза межами!");
        auto curr = head;
        for (size_t i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr->data;
    }

    void insert(size_t index, const T& val) {
        if (index > list_size) throw std::out_of_range("Невірний індекс для вставки!");
        if (index == 0) {
            push_front(val);
            return;
        }
        if (index == list_size) {
            push_back(val);
            return;
        }

        auto newNode = std::make_shared<Node<T>>(val);
        auto curr = head;
        for (size_t i = 0; i < index - 1; ++i) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
        list_size++;
    }

    void erase(size_t index) {
        if (index >= list_size) throw std::out_of_range("Невірний індекс для видалення!");
        if (index == 0) {
            pop_front();
            return;
        }

        auto curr = head;
        for (size_t i = 0; i < index - 1; ++i) {
            curr = curr->next;
        }
        curr->next = curr->next->next;
        list_size--;
    }

    int find(const T& val) const {
        auto curr = head;
        int index = 0;
        while (curr) {
            if (curr->data == val) return index;
            curr = curr->next;
            index++;
        }
        return -1;
    }

    
    friend std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<T>& list) {
        auto curr = list.head;
        os << "[ ";
        while (curr) {
            os << curr->data << " ";
            curr = curr->next;
        }
        os << "]";
        return os;
    }
};