#include <bits/stdc++.h>

using namespace std;

class node {
    public: int data;
    node * next;
    node(int value) {
        data = value;
        next = nullptr;
    }
};

void display(node * head) {
    node * temp = head;
    while (temp != nullptr) {
        cout << temp -> data << " ";
        temp = temp -> next;
    }
}

node * deleteatend(node * head) {
    if (head == nullptr) return nullptr;
    if (head -> next == nullptr) {
        delete head;
        return nullptr;
    }
    node * temp = head;
    while (temp -> next -> next != nullptr) {
        temp = temp -> next;
    }
    delete temp -> next;
    temp -> next = nullptr;
    return head;
}

int main() {
    node * head = new node(10);
    head -> next = new node(20);
    head -> next -> next = new node(30);
    head = deleteatend(head);
    display(head);
    return 0;
}