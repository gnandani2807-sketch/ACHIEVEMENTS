#include <iostream>

using namespace std;


class Node {
    public: 
    int data;
    Node * next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};


class Stack {
    private:
    
    Node * top;

    public:

        Stack() {
            top = NULL;
        }


    void push(int value) {
        Node * newNode = new Node(value);
        newNode -> next = top;
        top = newNode;
    }


    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow" << endl;
            return;
        }

        Node * temp = top;
        top = top -> next;
        delete temp;
    }


    int peek() {
        if (isEmpty()) {
            cout << "Stack is Empty" << endl;
            return -1;
        }

        return top -> data;
    }


    bool isEmpty() {
        return top == NULL;
    }


    void display() {
        if (isEmpty()) {
            cout << "Stack is Empty" << endl;
            return;
        }

        Node * temp = top;

        while (temp != NULL) {
            cout << temp -> data << " ";
            temp = temp -> next;
        }
        cout << endl;
    }
};

int main() {
    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);

    cout << "Stack: ";
    s.display();

    cout << "Top Element: " << s.peek() << endl;

    s.pop();

    cout << "After Pop: ";
    s.display();

    return 0;
}