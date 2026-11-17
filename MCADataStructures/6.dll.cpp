#include<stdio.h>
#include<stdlib.h>

//create node structure
typedef struct Node
{
    struct Node*prev;
    int data;
    struct Node *next;
} Node;

//create header node
Node *createheader()
{
    Node *header = (Node*)malloc(sizeof(Node));
    if(header==NULL){
        printf("Memory can not be allocated");
        exit(1);
    }
    header->prev=header;
    header->next=header;
    return header;
}

//insert between two nodes
void insertbetween(Node*a, Node*b, int x){
    Node*n =(Node *)malloc(sizeof(Node));
    if(n==NULL){
        printf("Memory can not be allocated");
        exit(1);
    }
    n->data=x;
    n->prev=a;
    n->next=b;
    a->next=n;
    b->prev=n;
}

//insert at front
void insertfront(Node *head, int x){
    insertbetween(head,head->next,x);
}

//insert at rear
void insertback(Node *head, int x){
    insertbetween(head->prev, head, x);
}

//display from first node
void displayforward(Node *head){
    Node *p ;
    if (head->next ==head)
    {
        printf("List is empty");
        return;
    }
    printf("forward: ");
    for(p=head->next; p!=head; p=p->next)
    {
        printf("%d ",p->data);
    }
    printf("\n");
}

//display from last node to first node
void displaybackward(Node *head){
    Node *p ;
    if (head->prev ==head)
    {
        printf("List is empty");
        return;
    }
    printf("backward: ");
    for(p=head->prev; p!=head; p=p->prev)
    {
        printf("%d ", p->data);
    }
    printf("\n");
}

//delete a known node
void deletenode(Node *p){
    (p->prev)->next = p->next;
    (p->next)->prev = p->prev;

    free(p);
}

//delete frist node
void deletefirst(Node *head){
    if(head->next == head)
    {
        printf("List is empty");
        return;
    }
    Node *p = head->next;
    deletenode(p);
}

//delete last node
void deletelast(Node *head){
    if(head->prev == head)
    {
        printf("List is empty");
        return;
    }
    deletenode(head->prev);
}

//delete the first node containing key
void deletekey(Node *head, int key){
    Node *p;
    for(p=head->next; p!=head; p=p->next)
    {
        if(p->data == key)
        {
            deletenode(p);
            return;
        }
    }
    printf("Key not found");
}

//free all nodes and then free header
void destroylist(Node *head){
    Node*p=head->next;
    Node *nextnode;
    while(p!=head)
    {
        nextnode=p->next;
        free(p);
        p=nextnode;
    }
    free(head);
}

int main(){
    Node *head=createheader();

    insertback(head,20);
    insertfront(head, 10);
    insertback(head,40);
    insertfront(head,5);

    printf("after insertion:\n");
    displayforward(head);
    displaybackward(head);

    deletefirst(head);

    printf("after deleting first element:\n");
    displayforward(head);

    deletelast(head);
    
    printf("after deleting last element:\n");
    displayforward(head);

    deletekey(head, 20);

    printf("after deleting key 20:\n");
    displayforward(head);
    displaybackward(head);

    destroylist(head);

    return 0;
}