#include <bits/stdc++.h>
using namespace std;

class node {
    public:
    int data;
    node * next;
    node*prev;
    node(int value) {
        data = value;
        next = nullptr;
        prev=nullptr;
    }
};
node*insertatbeg(node*head,int value){
    node*n=new node(value);
    if(head==nullptr){
        head=n;
        return head;
    }
    node*temp=head;
    n->next=head;
    head->prev=n;
    head=n;
    return(head);
}

void display(node*head)
{
    node*temp;
    temp=head;
    while(temp!=nullptr){
        cout<<temp->data<<" ";
        temp=temp=temp->next;
    }
}

int main() {
    
	node * head = new node(10);
    head -> next = new node(20);
    head -> next -> next = new node(30);
    head=insertatbeg(head,40);
    display(head);
    
    return 0;


}
