// single_list_template.h
#ifndef SINGLE_LIST_TEMPLATE_H
#define SINGLE_LIST_TEMPLATE_H

#include <iostream>
using namespace std;

template <typename T>
class SingleList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n = nullptr) : data(d), next(n) {}
    };
    Node* head;
    Node* tail;

public:
    SingleList() : head(nullptr), tail(nullptr) {}
    ~SingleList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Добавление в конец
    void add(const T& value) {
        Node* newNode = new Node(value);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Вставка после первого элемента с ключом key
    bool insertAfter(const T& key, const T& value) {
        Node* curr = head;
        while (curr && !(curr->data == key)) curr = curr->next;  // используем ==
        if (!curr) return false;
        Node* newNode = new Node(value, curr->next);
        curr->next = newNode;
        if (newNode->next == nullptr) tail = newNode;
        return true;
    }

    // Удаление первого элемента с ключом key (без возврата данных)
    bool remove(const T& key) {
        if (!head) return false;
        if (head->data == key) {
            Node* temp = head;
            head = head->next;
            delete temp;
            if (!head) tail = nullptr;
            return true;
        }
        Node* prev = head;
        Node* curr = head->next;
        while (curr && !(curr->data == key)) {
            prev = curr;
            curr = curr->next;
        }
        if (!curr) return false;
        prev->next = curr->next;
        if (curr == tail) tail = prev;
        delete curr;
        return true;
    }

    // Удаление элемента с возвратом его копии
    bool removeAndGet(const T& key, T& removedValue) {
        if (!head) return false;
        if (head->data == key) {
            removedValue = head->data;
            Node* temp = head;
            head = head->next;
            delete temp;
            if (!head) tail = nullptr;
            return true;
        }
        Node* prev = head;
        Node* curr = head->next;
        while (curr && !(curr->data == key)) {
            prev = curr;
            curr = curr->next;
        }
        if (!curr) return false;
        removedValue = curr->data;
        prev->next = curr->next;
        if (curr == tail) tail = prev;
        delete curr;
        return true;
    }

    // Проверка наличия элемента
    bool find(const T& key) const {
        Node* curr = head;
        while (curr) {
            if (curr->data == key) return true;
            curr = curr->next;
        }
        return false;
    }

    // Вывод списка
    void print() const {
        Node* curr = head;
        while (curr) {
            cout << curr->data << endl;
            curr = curr->next;
        }
    }

    bool isEmpty() const { return head == nullptr; }
};

#endif