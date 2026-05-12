#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>
#include <memory>

template <typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    size_t list_size;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        list_size = 0;
    }

    size_t size() const { return list_size; }
    bool empty() const { return list_size == 0; }

    
    void push_front(const T& val) {
        auto newNode = std::make_shared<Node<T>>(val);
        if (empty()) {
            head = tail = newNode;
        }
        else {
            newNode->next = head; 
            head->prev = newNode; 
            head = newNode;       
        }
        list_size++;
    }

    
    void push_back(const T& val) {
        auto newNode = std::make_shared<Node<T>>(val);
        if (empty()) {
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode; 
            tail = newNode;       
        }
        list_size++;
    }

    
    void pop_front() {
        if (empty()) throw std::underflow_error("Список порожній!");

        if (head == tail) { 
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->prev.reset(); 
        }
        list_size--;
    }

    
    void pop_back() {
        if (empty()) throw std::underflow_error("Список порожній!");

        if (head == tail) {
            head = tail = nullptr;
        }
        else {
           
            tail = tail->prev.lock();
            tail->next = nullptr;
        }
        list_size--;
    }

    
    T& operator[](size_t index) {
        if (index >= list_size) throw std::out_of_range("Індекс поза межами!");

        
        if (index < list_size / 2) {
            auto curr = head;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            return curr->data;
        }
        else {
            auto curr = tail;
            for (size_t i = list_size - 1; i > index; --i) curr = curr->prev.lock();
            return curr->data;
        }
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

    
    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<T>& list) {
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