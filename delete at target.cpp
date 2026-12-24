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

node * deleteattarget(node * head, int target) {
    if (head == nullptr) return nullptr;
    if (head->data == target) {
        node* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    node * temp = head;
    while (temp->next != nullptr && temp->next->data != target) {
        temp = temp->next;
    }
    if (temp->next != nullptr) {
        node* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
    }
    return head;
}

int main() {
    node * head = new node(10);
    head -> next = new node(20);
    head -> next -> next = new node(30);
    head = deleteattarget(head, 20);
    display(head);
    return 0;
}