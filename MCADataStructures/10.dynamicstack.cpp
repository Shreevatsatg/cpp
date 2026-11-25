#include<stdio.h>
#include<stdlib.h>
#include<iostream>
#include<climits>
#include<stdint.h>


using namespace std;

int *stack =NULL;
int top=-1;
int capacity=2;

void push(int value)
{
    if(top==capacity-1)
    {
        if(capacity>INT_MAX/2){
            printf("Stack overflow\n");
            return;
        }
        int newCapacity=capacity*2;
        if((size_t)newCapacity>SIZE_MAX/sizeof *stack){
            printf("request allocate is too large Stack overflow\n");
            return;
        }
        int *temp=static_cast<int *>(realloc(stack,(size_t)newCapacity*sizeof *stack));
        if(temp==NULL){
            printf("Stack overflow\n");
            return;
        }
        stack=temp;
        capacity = newCapacity;
        printf("capacity increased to %d\n",capacity);
    }
    top++;
    stack[top]=value;
    printf("pushed: %d\n",value);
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
    printf("poped: %d\n",value);
}

void peek(void)
{
    if(top==-1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("top element: %d\n",stack[top]);
}

void display(void){
    
    if(top==-1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Top-> ");
    for(int i=top; i>=0; i--)
        printf("%d ",stack[i]);
    printf("<-Bottom\n");
    printf("size: %d\n",top+1);
    printf("capacity: %d\n", capacity);
}

int main(void)
{
    push(5);
    push(4);
    push(3);
    push(2);
    push(1);
    display();
    pop();
    pop();
    display();
    push(10);
    push(20);
    push(30);
    push(40);
    push(50);
    display();
    return 0;
}