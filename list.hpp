#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        node *prev;
        node *next;
        T *value;

        node() : prev(nullptr), next(nullptr), value(nullptr) {}
        node(const T &val, node *p = nullptr, node *n = nullptr)
            : prev(p), next(n) {
            value = reinterpret_cast<T *>(operator new(sizeof(T)));
            new (value) T(val);
        }
        ~node() {
            if (value != nullptr) {
                value->~T();
                operator delete(value);
                value = nullptr;
            }
        }
    };

protected:
    node *head; // sentinel node (does not hold a value); head->next is first, head->prev is last
    size_t length;

    void init() {
        head = new node();
        head->prev = head;
        head->next = head;
        length = 0;
    }

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        ++length;
        return cur;
    }
    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        --length;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
        friend class list;
        friend class const_iterator;
    private:
        node *cur;
        const list *container;
    public:
        iterator() : cur(nullptr), container(nullptr) {}
        iterator(node *c, const list *cont) : cur(c), container(cont) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        /**
         * ++iter
         */
        iterator & operator++() {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        /**
         * iter--
         */
        iterator operator--(int) {
            if (cur == nullptr || cur->prev == container->head)
                throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->prev;
            return tmp;
        }
        /**
         * --iter
         */
        iterator & operator--() {
            if (cur == nullptr || cur->prev == container->head)
                throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        /**
         * *it
         */
        T & operator *() const {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            return *(cur->value);
        }
        /**
         * it->field
         */
        T * operator ->() const {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            return cur->value;
        }
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator==(const const_iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator!=(const iterator &rhs) const {
            return cur != rhs.cur;
        }
        bool operator!=(const const_iterator &rhs) const {
            return cur != rhs.cur;
        }
    };

    class const_iterator {
        friend class list;
        friend class iterator;
    private:
        node *cur;
        const list *container;
    public:
        const_iterator() : cur(nullptr), container(nullptr) {}
        const_iterator(node *c, const list *cont) : cur(c), container(cont) {}
        const_iterator(const iterator &other) : cur(other.cur), container(other.container) {}

        const_iterator operator++(int) {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        const_iterator & operator++() {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        const_iterator operator--(int) {
            if (cur == nullptr || cur->prev == container->head)
                throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->prev;
            return tmp;
        }
        const_iterator & operator--() {
            if (cur == nullptr || cur->prev == container->head)
                throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        const T & operator *() const {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            return *(cur->value);
        }
        const T * operator ->() const {
            if (cur == nullptr || cur == container->head)
                throw invalid_iterator();
            return cur->value;
        }
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator==(const const_iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator!=(const iterator &rhs) const {
            return cur != rhs.cur;
        }
        bool operator!=(const const_iterator &rhs) const {
            return cur != rhs.cur;
        }
    };

    list() {
        init();
    }
    list(const list &other) {
        init();
        for (node *p = other.head->next; p != other.head; p = p->next)
            insert(head, new node(*(p->value)));
    }
    virtual ~list() {
        clear();
        delete head;
    }
    list &operator=(const list &other) {
        if (this == &other)
            return *this;
        clear();
        for (node *p = other.head->next; p != other.head; p = p->next)
            insert(head, new node(*(p->value)));
        return *this;
    }
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (length == 0)
            throw container_is_empty();
        return *(head->next->value);
    }
    const T & back() const {
        if (length == 0)
            throw container_is_empty();
        return *(head->prev->value);
    }
    iterator begin() {
        return iterator(head->next, this);
    }
    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }
    iterator end() {
        return iterator(head, this);
    }
    const_iterator cend() const {
        return const_iterator(head, this);
    }
    virtual bool empty() const {
        return length == 0;
    }
    virtual size_t size() const {
        return length;
    }
    virtual void clear() {
        node *p = head->next;
        while (p != head) {
            node *nxt = p->next;
            delete p;
            p = nxt;
        }
        head->prev = head;
        head->next = head;
        length = 0;
    }
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this || pos.cur == nullptr)
            throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.cur, cur);
        return iterator(cur, this);
    }
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (pos.container != this || pos.cur == nullptr || pos.cur == head)
            throw invalid_iterator();
        if (length == 0)
            throw container_is_empty();
        node *nxt = pos.cur->next;
        erase(pos.cur);
        delete pos.cur;
        return iterator(nxt, this);
    }
    void push_back(const T &value) {
        insert(head, new node(value));
    }
    void pop_back() {
        if (length == 0)
            throw container_is_empty();
        node *p = head->prev;
        erase(p);
        delete p;
    }
    void push_front(const T &value) {
        insert(head->next, new node(value));
    }
    void pop_front() {
        if (length == 0)
            throw container_is_empty();
        node *p = head->next;
        erase(p);
        delete p;
    }
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (length <= 1)
            return;
        T **arr = reinterpret_cast<T **>(operator new(sizeof(T *) * length));
        size_t idx = 0;
        for (node *p = head->next; p != head; p = p->next)
            arr[idx++] = p->value;
        sjtu::sort<T *>(arr, arr + length,
            [](T * const &a, T * const &b) { return *a < *b; });
        node *prev = head;
        idx = 0;
        for (node *p = head->next; p != head; p = p->next) {
            p->value = arr[idx++];
        }
        operator delete(arr);
    }
    /**
     * merge two sorted lists into one (both in ascending order)
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other)
            return;
        node *a = head->next;
        node *b = other.head->next;
        node *tail = head;
        while (a != head && b != other.head) {
            if (*(b->value) < *(a->value)) {
                node *bn = b->next;
                tail->next = b;
                b->prev = tail;
                tail = b;
                b = bn;
            } else {
                tail->next = a;
                a->prev = tail;
                tail = a;
                a = a->next;
            }
        }
        if (a != head) {
            tail->next = a;
            a->prev = tail;
            tail = head->prev;
        } else if (b != other.head) {
            tail->next = b;
            b->prev = tail;
            tail = other.head->prev;
        }
        tail->next = head;
        head->prev = tail;
        length += other.length;
        other.head->prev = other.head;
        other.head->next = other.head;
        other.length = 0;
    }
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (length <= 1)
            return;
        node *p = head;
        do {
            node *tmp = p->next;
            p->next = p->prev;
            p->prev = tmp;
            p = tmp;
        } while (p != head);
    }
    /**
     * remove all consecutive duplicate elements from the container
     */
    void unique() {
        if (length <= 1)
            return;
        node *p = head->next;
        while (p->next != head) {
            if (*(p->value) == *(p->next->value)) {
                node *dup = p->next;
                erase(dup);
                delete dup;
            } else {
                p = p->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
