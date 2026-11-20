#include <stdio.h>
#include <stdlib.h>

typedef struct mynode{
    int data;
    struct mynode* next;
}*Node;

Node createNode(int x){
    Node n = (Node) malloc(sizeof(struct mynode));
    if(n == NULL){
        printf("out of memory");
        exit(1);
    }

    n->data = x;
    n->next = NULL;
    return n;
}

Node getnode(int x){
    return createNode(x);
}


void display(Node head){
    Node curr;
    if(head == NULL){
        printf("list is empty");
        return;
    }
    printf("Ring: ");
    curr = head;
    do{
        printf("%d ", curr->data);
        curr = curr->next;
    } while(curr != head);
    printf("(back to %d)\n", head->data);
}

int count(Node head){
    Node curr;
    int k=0;
    if(head==NULL){
        return 0;
    }
    curr=head;
    do{
        k++;
        curr=curr->next;
    }
    while(curr!=head);
    return k;
}

Node search(Node head, int key){
    Node curr;
    if(head==NULL)
        return NULL;
    curr=head;
    do{
        if(curr->data==key)
            return curr;
        curr=curr->next;
    }
    while(curr!=head);
    return NULL;
}

void insertfront(Node *head, Node *tail,int x){
    Node n=getnode(x);
    if(*head==NULL){
        n->next=n;
        *head =n;
        *tail =n;
        return;
    }

    n->next =*head;
    *head=n;
    (*tail)->next = *head;
}

void insertrear(Node *head, Node *tail, int x)
{
    Node n =getnode(x);
    if(*tail==NULL){
        n->next=n;
        *head =n;
        *tail =n;
        return;
    }
    n->next=*head;
    (*tail)->next=n;
    *tail=n;
}

int insertatpos(Node *head, Node *tail, int pos, int x)
{
    Node curr,n;
    int i;
    if(pos<1){
        return 0;
    }
    if(pos==1){
        insertfront(head,tail,x);
        return 1;
    }

    if(*head ==NULL)
        return 0;

    curr =*head;

    for(i = 1; i < pos - 1 && curr != *tail; i++)
        curr = curr->next;

    if(curr == *tail && i < pos - 1)
        return 0;

    if(curr == *tail)
    {
        insertrear(head, tail,x);
        return 1;
    }

    n=getnode(x);
    n->next=curr->next;
    curr->next=n;
    return 1;
}

int deletefront(Node *head,Node *tail, int *deletevalue)
{
    Node temp;
    if(*head==NULL)
        return 0;
    temp=*head;
    *deletevalue=temp->data;

    if(*head == *tail) //single node
    {
        *head=NULL;
        *tail=NULL;
    }
    else
    {
        *head =(*head)->next;
        (*tail)->next = *head;
    }
    free(temp);
    return 1;
}

int deleterear(Node *head,Node *tail,int *deletevalue)
{
    Node temp,prev;
    if(*head==NULL)
        return 0;
    temp=*tail;
    *deletevalue=temp->data;
    
    if(*head == *tail) //single node
    {
        *head=NULL;
        *tail=NULL;
    }
    else
    {
        prev=*head;
        while(prev->next != *tail)
            prev=prev->next;
        prev->next=*head;
        *tail=prev;
    }
    free(temp);
    return 1;
}

int deletekey(Node *head,Node *tail,int key){
    Node prev,curr;
    if(*head==NULL)
        return 0;
    if((*head)->data==key){
        int deletevalue;
        deletefront(head,tail,&deletevalue);
        return 1;
    }
    prev=*head;
    curr=(*head)->next;

    while(curr!=*head&&curr->data!=key){
        prev=curr;
        curr=curr->next;
    }
    if(curr==*head)
        return 0;
    prev->next=curr->next;

    if(curr==*tail)
        *tail=prev;
    free(curr);
    return 1;
}

void destroylist(Node *head,Node *tail)
{
    int deletevalue;
    while(*head!=NULL)
    {
        deletefront(head,tail,&deletevalue);
    }
}

void printmenu(void)
{
    printf("\n circular linked list menu: \n");
    printf("1. insert at frount\n");
    printf("2. insert at rear\n");
    printf("3. insert at pos\n");
    printf("4. delete from front\n");
    printf("5. delete from rear\n");
    printf("6. delete a key\n");
    printf("7. search\n");
printf("8. exit\n");
}

int main(void)
{
    Node head = NULL;
    Node tail = NULL;
    int choice;
    int value;
    int position;
    int deletedValue;
    Node found;

    do
    {
        printmenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            destroylist(&head, &tail);
            return 1;
        }

        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            insertfront(&head, &tail, value);
            break;
        case 2:
            printf("Enter value: ");
            scanf("%d", &value);
            insertrear(&head, &tail, value);
            break;
        case 3:
            printf("Enter position and value: ");
            scanf("%d %d", &position, &value);
            if (!insertatpos(&head, &tail, position, value))
                printf("Invalid position\n");
            break;
        case 4:
            if (deletefront(&head, &tail, &deletedValue))
                printf("Deleted: %d\n", deletedValue);
            else
                printf("List is empty\n");
            break;
        case 5:
            if (deleterear(&head, &tail, &deletedValue))
                printf("Deleted: %d\n", deletedValue);
            else
                printf("List is empty\n");
            break;
        case 6:
            printf("Enter key: ");
            scanf("%d", &value);
            if (!deletekey(&head, &tail, value))
                printf("Key not found\n");
            break;
        case 7:
            printf("Enter key: ");
            scanf("%d", &value);
            found = search(head, value);
            if (found != NULL)
                printf("Key found: %d\n", found->data);
            else
                printf("Key not found\n");
            break;
        case 8:
            break;
        default:
            printf("Invalid choice\n");
        }

        if (choice != 8)
            display(head);
    } while (choice != 8);

    destroylist(&head, &tail);
    return 0;
}


