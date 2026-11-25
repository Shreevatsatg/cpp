#include<stdio.h>

#define MAX 5

int stack[MAX];
int top=-1;

void push(int value)
{
    if(top==MAX-1)
    {
        printf("Stack overflow\n");
        return;
    }
    top++;
    stack[top]=value;

    printf("pushed: %d\n", value);
}

void pop(void)
{
    if(top==-1)
    {
        printf("Stack underflow\n");
        return;
    }
    int value=stack[top];
    top--;

    printf("popped: %d\n", value);
}

void peek(void)
{
    if(top==-1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("top element: %d\n", stack[top]);
}

void display(void)
{
    if(top==-1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Top-> ");
    for(int i=top; i>=0; i--)
        printf("%d ", stack[i]);
    printf("<-Bottom\n");
}

int main(void)
{

}