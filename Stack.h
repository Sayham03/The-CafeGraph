#ifndef STACK_H
#define STACK_H

// Stack (implemented with linked list).
// Only char and double are needed by the bill splitter.
// The implementations are compiled explicitly in Stack.cpp.
template <typename T>
class Stack {
private:
    class StackNode;

    StackNode* topNode;
    int count;

public:
    Stack();
    ~Stack();

    void push(const T& value);
    T pop();
    T peek() const;
    bool isEmpty() const;
    int size() const;
};

#endif
