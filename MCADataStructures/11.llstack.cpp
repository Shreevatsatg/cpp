#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

typedef struct node{
    int data;
    struct node *next;
}*NODE;

NODE top=NULL;

void push(int value)
{
    NODE newNode = static_cast<NODE>(malloc(sizeof *newNode));
    if(newNode ==NULL){
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data=value;

    //link the new node to the old top first
    newNode->next=top;

    //then move top to the new node
    top=newNode;

    printf("pushed: %d\n",value);

}

void pop(void)
{
    if(top ==NULL){
        printf("stack underflow");
        return;
    }
    NODE temp = top;
    int value=temp->data;
    top=top->next;
    free(temp);
    printf("popped: %d\n",value);
}

void peek(void){
    if(top ==NULL){
        printf("stack is empty");
        return;
    }
    printf("Top element is: %d\n", top->data);
}

void display(void)
{
    if(top ==NULL){
        printf("stack is empty");
        return;
    }
    printf("Top-> ");
    for(NODE p=top; p!=NULL; p=p->next)
        printf("%d ",p->data);
    printf("<-Bottom\n");
}

void clearStack(void)
{
    while(top !=NULL){
        NODE temp = top;
        top=top->next;
        free(temp);
    }
}

int main(void){
    int choice, value;
    while(1){
        printf("\n1.Push\t2.Pop\t3.Peek\t4.Display\t5.Exit\nEnter your choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1: printf("Enter the value to be pushed: ");
                    scanf("%d", &value);
                    push(value);
                    break;
            case 2: pop();
                    break;
            case 3: peek();
                    break;
            case 4: display();
                    break;
            case 5: exit(0);
            default: printf("Invalid choice\n");
        }
    }
}