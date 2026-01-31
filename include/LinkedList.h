#pragma once
#include <iostream>
#include <string>
#include<sstream>
using namespace std;


template <typename K, typename V>
struct Node {
    K key;
    V value;
    Node* prev;
    Node* next;

    Node(const K& k, const V& v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};


template <typename K, typename V>
class DoublyLinkedList {
private:
    Node<K, V>* head;
    Node<K, V>* tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    Node<K,V>* push_front(const K& key, const V& value) {
        Node<K, V>* newNode = new Node<K, V>(key, value);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
        return newNode;
    }

    Node<K, V>* push_back(const K& key, const V& value) {
        Node<K, V>* newNode = new Node<K, V>(key, value);

        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
        return newNode;
    }
    Node<K, V>* pop_front() {
        if (!empty())

        {
            Node<K, V>* temp = head;
            head = head->next;

            if (head != nullptr) {
                head->prev = nullptr;
            }
            else {
                tail = nullptr;
            }


            size--;
            return temp;
        }
    }

    Node<K, V>* pop_back() {
        if (!empty())
        {
            Node<K, V>* temp = tail;
            tail = tail->prev;

            if (tail != nullptr) {
                tail->next = nullptr;
            }
            else {
                head = nullptr;
            }

            size--;
            return temp;
        }
    }

    Node<K, V>* find(const K& key) {
        Node<K, V>* current = head;
        while (current != nullptr) {
            if (current->key == key) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    void move_to_front(Node<K, V>* node) {
        if (node == nullptr || node == head) {
            return;
        }

        if (node == tail) {
            tail = node->prev;
            tail->next = nullptr;
        }
        else {
            node->prev->next = node->next;
            node->next->prev = node->prev;
        }

        node->prev = nullptr;
        node->next = head;
        head->prev = node;
        head = node;
    }

    

 

    bool empty() const {
        return head == nullptr;
    }

    int getSize() const{
        return size;
    }


    void clear() {
        while (!empty()) {
            pop_front();
        }
    }
    Node<K, V>* getHead() const { return head; }
    Node<K, V>* getTail() const { return tail; }

    
 
    std::string toString() const {
        std::stringstream ss;
        Node<K, V>* current = head;

        ss << "[";
        while (current != nullptr) {
            ss << "(" << current->key << ": " << current->value << ")";
            if (current->next != nullptr) {
                ss << " <-> ";
            }
            current = current->next;
        }
        ss << "]";

        return ss.str();
    }
    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<K, V>& list) {
        os << list.toString();
        return os;
    }
};

