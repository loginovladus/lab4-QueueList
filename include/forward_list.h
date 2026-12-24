#include <iostream>
#include <vector>

template<typename T>
class ForwardList
{
protected:
    struct TNode {
        T value;
        TNode* next;
    };

    TNode* first;
    TNode* last;
    int sz;

    void Clear() {
        while (first != nullptr) {
            TNode* tmp = first->next;
            delete first;
            first = tmp;
        }
        last = nullptr;
        sz = 0;
    }

public:
    ForwardList() : first(nullptr), last(nullptr), sz(0) {}

    ForwardList(const std::vector<T>& vec) : first(nullptr), last(nullptr), sz(0) {
        if (vec.empty()) return;

        for (const T& v : vec) {
            Push_Back(v);
        }
    }

    ForwardList(const ForwardList<T>& list) : first(nullptr), last(nullptr), sz(0) {
        TNode* tmp = list.first;
        if (tmp != nullptr) {
            TNode* NewElem = new TNode{tmp->value, nullptr};
            first = NewElem;
            TNode* NewList = first;
            for (tmp = tmp->next; tmp != nullptr; tmp = tmp->next) {
                NewElem = new TNode{tmp->value, nullptr};
                NewList->next = NewElem;
                NewList = NewList->next;
            }
            last = NewElem;
            sz = list.sz;
        }
    }

    ForwardList<T>& operator=(const ForwardList<T>& other) {
        if (this != &other) {
            Clear();
            TNode* tmp = other.first;
            if (tmp != nullptr) {
                TNode* NewElem = new TNode{tmp->value, nullptr};
                first = NewElem;
                TNode* NewList = first;
                for (tmp = tmp->next; tmp != nullptr; tmp = tmp->next) {
                    NewElem = new TNode{tmp->value, nullptr};
                    NewList->next = NewElem;
                    NewList = NewList->next;
                }
                last = NewElem;
                sz = other.sz;
            }
        }
        return *this;
    }

    ~ForwardList() {
        Clear();
    }

    void Push_Front(const T& val) {
        TNode* New = new TNode{val, first};
        first = New;
        if (last == nullptr) {
            last = New;
        }
        sz++;
    }

    void Push_Back(const T& val) {
        TNode* New = new TNode{val, nullptr};
        if (first == nullptr) {
            first = last = New;
        } else {
            last->next = New;
            last = New;
        }
        sz++;
    }

    void Pop_Front() {
        if (first == nullptr) {
            throw 1;
        }
        TNode* tmp = first;
        first = first->next;
        delete tmp;
   
        if (first == nullptr) {
            last = nullptr;
        }
        sz--;
    }    
   

    T& operator[](int index) {
        if (index < 0 || index >= sz) {
            throw 1;
        }
        TNode* tmp = first;
        for (int i = 0; i < index; i++) {
            tmp = tmp->next;
        }
        return tmp->value;
    }

    int Size() const { return sz; }

    bool Empty() const { return sz == 0; }

    void PushAt(int index, const T& val) {
        TNode* tmp = first;
        for (int i = 0; i < index - 1; i++) {
            tmp = tmp->next;
        }
        TNode* newNode = new TNode{val, nullptr};
        TNode* nextNode = tmp->next;
        tmp->next = newNode;
        newNode->next = nextNode;
        sz++;
    }

    void DeleteAt(int index) {
        TNode* tmp = first;
        for (int i = 0; i < index - 1; ++i) {
            tmp = tmp->next;
        }
        TNode* DeleteNode = tmp->next;
        tmp->next = DeleteNode->next;
        delete DeleteNode;
        sz--;
    }
};

template<typename U>
class Queue : private ForwardList<U> {
public:
    Queue() : ForwardList<U>() {}
    Queue(const std::vector<U>& vec) : ForwardList<U>(vec) {}

    void Push(const U& val) {
        this->Push_Back(val);
    }

    void Pop() {
        this->Pop_Front();
    }

    U& Front() {
        if (this->Empty()) {
            throw 1;
        }
        return this->first->value;
    }

    U& Back() {
        if (this->Empty()) {
            throw 1;
        }
        return this->last->value;
    }

    int Size() const { return this->sz; }
    bool Empty() const { return this->sz == 0; }
};

template<typename U>
class Deque : private ForwardList<U> {
private:
    using typename ForwardList<U>::TNode;

public:
    Deque() : ForwardList<U>() {}
    Deque(const std::vector<U>& vec) : ForwardList<U>(vec) {}

    void Push_Front(const U& val) {
        ForwardList<U>::Push_Front(val);
    }

    void Push_Back(const U& val) {
        ForwardList<U>::Push_Back(val);
    }

    void Pop_Front() {
        ForwardList<U>::Pop_Front();
    }

    void Pop_Back() {
        if (this->Empty()) {
            throw 1;
        }
        if (this->first == this->last) {
            delete this->first;
            this->first = nullptr;
            this->last = nullptr;
        } else {
            TNode* tmp = this->first;
            while (tmp->next != this->last) {
                tmp = tmp->next;
            }
            delete this->last;
            this->last = tmp;
            this->last->next = nullptr;
        }
        this->sz--;
    }

    U& Front() {
        if (this->Empty()) {
            throw 1;
        }
        return this->first->value;
    }

    U& Back() {
        if (this->Empty()) {
            throw 1;
        }
        return this->last->value;
    }

    int Size() const { return this->sz; }
    bool Empty() const { return this->sz == 0; }
};
