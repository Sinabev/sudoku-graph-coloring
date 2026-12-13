#pragma once

#include <stdexcept>
#include <utility>
#include <cstddef>
#include "memory.hpp"

template <class T>
class List {
private:
    struct Node {
        T m_data;
        Node* m_prev;
        Node* m_next;

        Node(T data) : m_data(data), m_prev(nullptr), m_next(nullptr) { }
    };

    Node* m_head;
    Node* m_tail;
    size_t m_size;

public:
    List() : m_head(nullptr), m_tail(nullptr), m_size(0) { }
    
    // Destructor
    ~List() { clear(); }

    void clear() {
        Node* current = m_head;
        while (current != nullptr) {
            Node* next = current->m_next;
            delete current;
            current = next;
        }
        m_head = m_tail = nullptr;
        m_size = 0;
    }

    size_t size() const {
        return m_size;
    }

    // Copy constructor
    List(const List& other) : m_head(nullptr), m_tail(nullptr), m_size(0) {
        for (auto it = other.begin(); it != other.end(); ++it) {
            push_back(*it);
        }
    }

    // Move constructor
    List(List&& other) : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
        other.m_head = nullptr;
        other.m_tail = nullptr;
        other.m_size = 0;
    }

    // Copy assignment
    List& operator=(const List& other) {
        if (this != &other) {
            List temp(other);
            std::swap(m_head, temp.m_head);
            std::swap(m_tail, temp.m_tail);
            std::swap(m_size, temp.m_size);
        }
        return *this;
    }

    // Move assignment
    List& operator=(List&& other) {
        if (this != &other) {
            // Delete existing nodes using leak detector's operator delete
            clear();
            
            m_head = other.m_head;
            m_tail = other.m_tail;
            m_size = other.m_size;
            
            other.m_head = nullptr;
            other.m_tail = nullptr;
            other.m_size = 0;
        }
        return *this;
    }

private:
    // Helper function for inserting for the first time
    inline void initiate(T data) {
        m_head = m_tail = new Node(data);
        m_size = 1;
    }

    // Helper function for removing the only element
    inline T deplete() {
        T data = m_head->m_data;
        delete m_head;
        m_head = m_tail = nullptr;
        m_size = 0;
        return data;
    }

    // Helper function to connect two nodes
    static inline void hook(Node* prev, Node* next) {
        if (prev) prev->m_next = next;
        if (next) next->m_prev = prev;
    }

public:
    void push_back(T data) {
        if (m_head == nullptr) {
            m_head = m_tail = new Node(data);
            m_size = 1;
            return;
        }
        Node* node = new Node(data);
        hook(m_tail, node);
        m_tail = node;
        m_size++;
    }

    void push_front(T data) {
        if (m_head == nullptr) {
            m_head = m_tail = new Node(data);
            m_size = 1;
            return;
        }
        Node* node = new Node(data);
        hook(node, m_head);
        m_head = node;
        m_size++;
    }

    T pop_back() {
        if (m_head == nullptr) {
            throw std::logic_error("Cannot pop from empty list");
        }
        T data = m_tail->m_data;
        if (m_head == m_tail) {
            delete m_tail;
            m_head = m_tail = nullptr;
            m_size = 0;
            return data;
        }
        Node* new_tail = m_tail->m_prev;
        delete m_tail;
        m_tail = new_tail;
        m_tail->m_next = nullptr;
        m_size--;
        return data;
    }

    T pop_front() {
         if (m_head == nullptr) {
            throw std::logic_error("Cannot pop from empty list");
        }
        T data = m_head->m_data;
        if (m_head == m_tail) {
            delete m_head;
            m_head = m_tail = nullptr;
            m_size = 0;
            return data;
        }
        Node* new_head = m_head->m_next;
        delete m_head;
        m_head = new_head;
        m_head->m_prev = nullptr;
        m_size--;
        return data;
    }

    class Iterator {
    private:
        Node* m_node;
        Iterator(Node* node) : m_node(node) { }
        friend class List;

    public:
        bool operator==(Iterator other) const {
            return m_node == other.m_node;
        }

        bool operator!=(Iterator other) const {
            return !(*this == other);
        }

        T& operator*() {
            if (!m_node) throw std::range_error("Cannot dereference end iterator");
            return m_node->m_data;
        }

        Iterator next() {
            if (!m_node || !m_node->m_next) 
                throw std::range_error("No next iterator available");
            return Iterator(m_node->m_next);
        }

        // prefix increment
        Iterator operator++() {
            if (!m_node) throw std::range_error("Cannot increment end iterator");
            m_node = m_node->m_next;
            return *this;
        }

        // postfix increment
        Iterator operator++(int) {
            if (!m_node) throw std::range_error("Cannot increment end iterator");
            Iterator temp = *this;
            m_node = m_node->m_next;
            return temp;
        }
    };

    class ConstIterator {
    private:
        const Node* m_node;
        ConstIterator(const Node* node) : m_node(node) { }
        friend class List;

    public:
        bool operator==(ConstIterator other) const {
            return m_node == other.m_node;
        }

        bool operator!=(ConstIterator other) const {
            return !(*this == other);
        }

        const T& operator*() const {
            if (!m_node) throw std::range_error("Cannot dereference end iterator");
            return m_node->m_data;
        }

        ConstIterator next() {
            if (!m_node || !m_node->m_next) 
                throw std::range_error("No next iterator available");
            return ConstIterator(m_node->m_next);
        }

        // prefix increment
        ConstIterator operator++() {
            if (!m_node) throw std::range_error("Cannot increment end iterator");
            m_node = m_node->m_next;
            return *this;
        }

        // postfix increment
        ConstIterator operator++(int) {
            if (!m_node) throw std::range_error("Cannot increment end iterator");
            ConstIterator temp = *this;
            m_node = m_node->m_next;
            return temp;
        }
    };

    Iterator begin() {
        return Iterator(m_head);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    ConstIterator begin() const {
        return ConstIterator(m_head);
    }

    ConstIterator end() const {
        return ConstIterator(nullptr);
    }

    Iterator insert(Iterator iter, T data) {
        if (iter == begin()) {
            push_front(data);
            return begin();
        }
        if (iter == end()) {
            push_back(data);
            return Iterator(m_tail);
        }
        
        Node* newNode = new Node(data);
        Node* nextNode = iter.m_node;
        Node* prevNode = nextNode->m_prev;
        
        hook(prevNode, newNode);
        hook(newNode, nextNode);
        
        m_size++;
        return Iterator(newNode);
    }

    Iterator remove(Iterator iter) {
        if (m_size == 0) throw std::logic_error("Cannot remove from empty list");
        if (iter == end()) throw std::logic_error("Cannot remove end iterator");
        
        Node* nodeToRemove = iter.m_node;
        Node* nextNode = nodeToRemove->m_next;
        Node* prevNode = nodeToRemove->m_prev;
        
        if (nodeToRemove == m_head) {
            pop_front();
            return begin();
        }
        if (nodeToRemove == m_tail) {
            pop_back();
            return end();
        }
        
        hook(prevNode, nextNode);
        delete nodeToRemove;
        m_size--;
        
        return Iterator(nextNode);
    }
};
