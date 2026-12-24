#include <iostream>
using namespace std;

class ArrayStack {
public:
    int *stack;
    int size;
    int top;
    ArrayStack(int n) {
        size = n;
        top = -1;
        stack = new int[size];
    }  
    void push(int value) {
        if (top == size - 1) {
            cout << "Stack Overflow" << endl;
        } else {
            top++;
            stack[top] = value;
        }
    }
     int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow" << endl;
            return -1;
        } else {
            return stack[top--];
        }
    }
    int peek() {
        if (isEmpty()) {
            cout << "Stack is Empty" << endl;
            return -1;
        }
        return stack[top];
    }
    bool isEmpty() {
        return top == -1;
    }
};

int main() {
    ArrayStack s(5);

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    s.pop();
    
    while (!s.isEmpty()) {
        cout << s.peek() << " ";
        s.pop();
    }
    cout << endl;
     return 0;
}