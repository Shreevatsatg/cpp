#include<iostream>

using namespace std;

/*
linked list functions :
1. insert at head (push front)
2. insert at rear (push back)
3. insert at position (1-based)
4. insert in sorted order
5. delete from front (pop front)
6. delete from rear (pop back)
7. delete by key
8. sort using bubble sort
*/

struct node{
    int data;
    node* next;
    
    node(int val):data(val),next(nullptr){}
};

void printlist(node* head){
    node* current=head;
    while(current!=nullptr){
        cout<<current->data<<"->";
        current =current->next;
    }
    cout<<"nullptr"<<endl;
}

void insertathead(node*& head, int val){
    node* newnode=new node(val);
    newnode->next=head;
    head=newnode;
}

void insertatrear(node*& head, int val){
    node* newnode=new node(val);
    if(head==nullptr){
        head=newnode;
        return;
    }
    node* current=head;
    while(current->next!=nullptr){
        current=current->next;
    }
    current->next=newnode;
}

void insertatrearwithtail(node*& head, node*& tail, int val){
    node* newnode=new node(val);
    if(head==nullptr){
        head=newnode;
        tail=newnode;
        return;
    }
    tail->next=newnode;
    tail=newnode;
}

void insertatposition(node*& head, int val, int pos){
    if(pos<1){
        cout<<"Invalid position"<<endl;
        return;
    }
    if(pos==1){
        insertathead(head, val);
        return;
    }
    node* current=head;
    for(int i=1; i<pos-1 && current!=nullptr; i++){
        current=current->next;
    }
    if(current==nullptr){
        cout<<"Position out of range"<<endl;
        return;
    }
    node* newnode=new node(val);
    newnode->next=current->next;
    current->next=newnode;
}

void insertinsorted(node*& head, int val){
    if(head==nullptr || val<=head->data){
        insertathead(head, val);
        return;
    }
    node* newnode=new node(val);
    node* current=head;
    while(current->next!=nullptr && current->next->data<val){
        current=current->next;
    }
    newnode->next=current->next;
    current->next=newnode;
}

void sortlist(node* head){
    int swapped;
    do{
        swapped=0;
        node* current=head;
        while(current!=nullptr && current->next!=nullptr){
            if(current->data>current->next->data){
                int temp=current->data;
                current->data=current->next->data;
                current->next->data=temp;
                swapped=1;
            }
            current=current->next;
        }
    }while(swapped);
}

void deletefromfront(node*& head){
    if(head==nullptr){
        cout<<"List is empty"<<endl;
        return;
    }
    node* temp=head;
    head=head->next;
    delete temp;
}

void deletefromrear(node*& head){
    if(head==nullptr){
        cout<<"List is empty"<<endl;
        return;
    }
    if(head->next==nullptr){
        delete head;
        head=nullptr;
        return;
    }
    node* current=head;
    while(current->next->next!=nullptr){
        current=current->next;
    }
    delete current->next;
    current->next=nullptr;
}

void deletebykey(node*& head, int key){
    if(head==nullptr){
        cout<<"List is empty"<<endl;
        return;
    }
    if(head->data==key){
        deletefromfront(head);
        return;
    }
    node* current=head;
    while(current->next!=nullptr && current->next->data!=key){
        current=current->next;
    }
    if(current->next==nullptr){
        cout<<"Key "<<key<<" not found"<<endl;
        return;
    }
    node* temp=current->next;
    current->next=temp->next;
    delete temp;
}

int main(){
    node* head =nullptr;

    node* first=new node(10);
    node* second=new node(20);
    node* third=new node(30);

    head=first;
    first->next=second;
    second->next=third;

    cout<<"Initial list: ";
    printlist(head);

    insertathead(head,5);
    cout<<"After insert at head (5): ";
    printlist(head);

    insertatrear(head,40);
    cout<<"After insert at rear (40): ";
    printlist(head);

    insertatposition(head,15,3);
    cout<<"After insert at position 3 (15): ";
    printlist(head);

    insertinsorted(head,25);
    cout<<"After insert in sorted order (25): ";
    printlist(head);

    deletefromfront(head);
    cout<<"After delete from front: ";
    printlist(head);

    deletefromrear(head);
    cout<<"After delete from rear: ";
    printlist(head);

    deletebykey(head,20);
    cout<<"After delete by key (20): ";
    printlist(head);

    node* tailHead=nullptr;
    node* tail=nullptr;
    insertatrearwithtail(tailHead,tail,10);
    insertatrearwithtail(tailHead,tail,20);
    insertatrearwithtail(tailHead,tail,30);
    cout<<"List built with head+tail insertion: ";
    printlist(tailHead);

    node* unsortedHead=nullptr;
    insertatrear(unsortedHead,30);
    insertatrear(unsortedHead,10);
    insertatrear(unsortedHead,20);
    cout<<"Before linked-list sort: ";
    printlist(unsortedHead);
    sortlist(unsortedHead);
    cout<<"After linked-list bubble sort: ";
    printlist(unsortedHead);

    return 0;
}


/*
c implementation for reference

// C implementation
#include <stdio.h>
#include <stdlib.h>

// linked list functions :
// 1. insert at head (push front)
// 2. insert at rear (push back)
// 3. insert at position (1-based)
// 4. insert in sorted order
// 5. delete from front (pop front)
// 6. delete from rear (pop back)
// 7. delete by key
// 8. sort using bubble sort

typedef struct node {
    int data;
    struct node* next;
} node;

// Helper function to replace the C++ constructor
node* createnode(int val) {
    node* newnode = (node*)malloc(sizeof(node)); //(node* ->is to cast the address reference passed by malloc to node* type (type casting))
    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newnode->data = val;
    newnode->next = NULL;
    return newnode;
}

void printlist(node* head) {
    node* current = head;
    while (current != NULL) {
        printf("%d->", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// C uses a double pointer (node**) instead of C++ reference (node*&)
void insertathead(node** head, int val) {
    node* newnode = createnode(val);
    newnode->next = *head;
    *head = newnode;
}

void insertatrear(node** head, int val) {
    node* newnode = createnode(val);
    if (*head == NULL) {
        *head = newnode;
        return;
    }
    node* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newnode;
}

void insertatrearwithtail(node** head, node** tail, int val) {
    node* newnode = createnode(val);
    if (*head == NULL) {
        *head = newnode;
        *tail = newnode;
        return;
    }
    (*tail)->next = newnode;
    *tail = newnode;
}

void insertatposition(node** head, int val, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }
    if (pos == 1) {
        insertathead(head, val);
        return;
    }
    node* current = *head;
    int i;
    for (i = 1; i < pos - 1 && current != NULL; i++) {
        current = current->next;
    }
    if (current == NULL) {
        printf("Position out of range\n");
        return;
    }
    node* newnode = createnode(val);
    newnode->next = current->next;
    current->next = newnode;
}

void insertinsorted(node** head, int val) {
    if (*head == NULL || val <= (*head)->data) {
        insertathead(head, val);
        return;
    }
    node* newnode = createnode(val);
    node* current = *head;
    while (current->next != NULL && current->next->data < val) {
        current = current->next;
    }
    newnode->next = current->next;
    current->next = newnode;
}

void sortlist(node* head) {
    int swapped;
    do {
        swapped = 0;
        node* current = head;
        while (current != NULL && current->next != NULL) {
            if (current->data > current->next->data) {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = 1;
            }
            current = current->next;
        }
    } while (swapped);
}

void deletefromfront(node** head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    node* temp = *head;
    *head = (*head)->next;
    free(temp);
}

void deletefromrear(node** head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }
    node* current = *head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    free(current->next);
    current->next = NULL;
}

void deletebykey(node** head, int key) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    if ((*head)->data == key) {
        deletefromfront(head);
        return;
    }
    node* current = *head;
    while (current->next != NULL && current->next->data != key) {
        current = current->next;
    }
    if (current->next == NULL) {
        printf("Key %d not found\n", key);
        return;
    }
    node* temp = current->next;
    current->next = temp->next;
    free(temp);
}

int main() {
    node* head = NULL;

    node* first = createnode(10);
    node* second = createnode(20);
    node* third = createnode(30);

    head = first;
    first->next = second;
    second->next = third;

    printf("Initial list: ");
    printlist(head);

    insertathead(&head, 5); // Pass the address of head
    printf("After insert at head (5): ");
    printlist(head);

    insertatrear(&head, 40);
    printf("After insert at rear (40): ");
    printlist(head);

    insertatposition(&head, 15, 3);
    printf("After insert at position 3 (15): ");
    printlist(head);

    insertinsorted(&head, 25);
    printf("After insert in sorted order (25): ");
    printlist(head);

    deletefromfront(&head);
    printf("After delete from front: ");
    printlist(head);

    deletefromrear(&head);
    printf("After delete from rear: ");
    printlist(head);

    deletebykey(&head, 20);
    printf("After delete by key (20): ");
    printlist(head);

    node* tailHead = NULL;
    node* tail = NULL;
    insertatrearwithtail(&tailHead, &tail, 10);
    insertatrearwithtail(&tailHead, &tail, 20);
    insertatrearwithtail(&tailHead, &tail, 30);
    printf("List built with head+tail insertion: ");
    printlist(tailHead);

    node* unsortedHead = NULL;
    insertatrear(&unsortedHead, 30);
    insertatrear(&unsortedHead, 10);
    insertatrear(&unsortedHead, 20);
    printf("Before linked-list sort: ");
    printlist(unsortedHead);
    sortlist(unsortedHead);
    printf("After linked-list bubble sort: ");
    printlist(unsortedHead);

    return 0;
}
*/