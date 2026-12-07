#include "../include/Stack.h"


template <typename T>
class Stack<T>::StackNode {
public:
    T data;
    StackNode* next;

    StackNode(const T& value)
        : data(value), next(nullptr) {}
};

template <typename T>
Stack<T>::Stack()
    : topNode(nullptr), count(0) {}

template <typename T>
Stack<T>::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

template <typename T>
void Stack<T>::push(const T& value) {
    StackNode* newNode = new StackNode(value);
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

template <typename T>
T Stack<T>::pop() {
    T value = topNode->data;
    StackNode* temp = topNode;

    topNode = topNode->next;
    delete temp;
    count--;

    return value;
}

template <typename T>
T Stack<T>::peek() const {
    return topNode->data;
}

template <typename T>
bool Stack<T>::isEmpty() const {
    return topNode == nullptr;
}

template <typename T>
int Stack<T>::size() const {
    return count;
}

// Explicit instantiation keeps the stack implementation in this source file.
template class Stack<char>;
template class Stack<double>;
