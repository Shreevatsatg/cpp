#include <stdio.h>
#include <stdlib.h>

typedef struct dnode
{
  struct dnode *prev;
  int data;
  struct dnode *next;
}DNode;
/*create the permanent header node*/

DNode *createHeader()
{
    DNode *header = (DNode *) malloc(sizeof(DNode));
    if(header == NULL)
    {
        printf("memory allocation failed\n");
        exit(1);
    }
    /* empty circular DLL */
    header ->prev = header;
    header ->next = header;
    return header;
}
int isEmpty(DNode *header)
{
    return header->next == header;
}

DNode *getnode(int x)
{
    DNode *n = (DNode *)malloc(sizeof(DNode));

    if(n== NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    n->data = x;
    n->prev = NULL;
    n->next = NULL;
    return n;
}
/* insert new node between a and b */
void insertBetween(DNode *a,DNode *b,int x)
{
    DNode *n = getnode(x);
    n->prev = a;
    n->next = b;

    a->next=n;
    b->prev=n;
}
void insertFront(DNode *header, int x)
{
    insertBetween(header,header->next,x);
}

void insertRear(DNode *header,int x)
{
    insertBetween(header->prev, header, x);
}

void displayForward(DNode *header)
{
    DNode *p;

    if(isEmpty(header))
    {
        printf("List is empty\n");
        return;
    }
    printf("Forward : ");

    for (p = header->next; p!= header; p = p->next)
        printf("%d ",p->data);
    printf("\n");
}

void displaybackwards(DNode* header)
{
DNode *p;

    if(isEmpty(header))
    {
        printf("List is empty\n");
        return;
    }
    printf("Backward : ");

    for(p=header->prev; p!= header; p = p->prev)
        printf("%d ",p->data);
printf("\n");
}
int count(DNode *header)
{
    int k = 0;
    DNode *p;

    for(p=header->next; p!= header; p = p->next)
        k++;
    return k;
}
DNode *search(DNode *header, int key)
{
    DNode *p;

    for(p=header->next; p!= header; p = p->next)
        if(p->data == key)
            return p;
    return NULL;
}

void deleteNode(DNode *p)
{
    p->prev->next = p->next;
    p->next->prev = p->prev;
    free(p);
}

int deleteFront(DNode *header, int* deletedValue)
{
    DNode *first;
    if(isEmpty(header))
        return 0;

    first = header->next;
    *deletedValue = first->data;

    deleteNode(first);
    return 1;
}

int deleteRear(DNode *header, int* deletedValue)
{
    DNode *last;
    if(isEmpty(header))
        return 0;

    last = header->prev;
    *deletedValue = last->data;

    deleteNode(last);
    return 1;
}

int deleteKey(DNode *header, int key, int* deletedValue)
{
    DNode *p;
    p = search(header, key);

    if(p == NULL)
        return 0;
    *deletedValue = key;
    deleteNode(p);
    return 1;
}

void destroyList(DNode *header)
{
    DNode *p =header->next;
    DNode *nextNode;
    while(p!=header)
    {
        nextNode = p->next;
        free(p);
        p = nextNode;
    }
}

void printMenu(void)
{
    printf("1. Insert Front\n");
    printf("2. Insert Rear\n");
    printf("3. Delete Front\n");
    printf("4. Delete Rear\n");
    printf("5. Delete Key\n");
    printf("6. Display Forward\n");
    printf("7. Display Backward\n");
    printf("8. Count Nodes\n");
    printf("9. Exit\n");
}

int main(void)
{
    DNode *header = createHeader();
    int choice;
    int value;

    while(1)
    {
        printMenu();
        printf("Enter choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            destroyList(header);
            free(header);
            return 1;
        }

        switch(choice)
        {
            case 1:
            case 2:
                printf("Enter value: ");
                if(scanf("%d", &value) != 1)
                {
                    printf("Invalid input\n");
                    destroyList(header);
                    free(header);
                    return 1;
                }
                if(choice == 1)
                    insertFront(header, value);
                else
                    insertRear(header, value);
                break;

            case 3:
                if(deleteFront(header, &value))
                    printf("Deleted: %d\n", value);
                else
                    printf("List is empty\n");
                break;

            case 4:
                if(deleteRear(header, &value))
                    printf("Deleted: %d\n", value);
                else
                    printf("List is empty\n");
                break;

            case 5:
                printf("Enter value to delete: ");
                if(scanf("%d", &value) != 1)
                {
                    printf("Invalid input\n");
                    destroyList(header);
                    free(header);
                    return 1;
                }
                if(deleteKey(header, value, &value))
                    printf("Deleted: %d\n", value);
                else
                    printf("Value not found\n");
                break;

            case 6:
                displayForward(header);
                break;

            case 7:
                displaybackwards(header);
                break;

            case 8:
                printf("Node count: %d\n", count(header));
                break;

            case 9:
                destroyList(header);
                free(header);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}

