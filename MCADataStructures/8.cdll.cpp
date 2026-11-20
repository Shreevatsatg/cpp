#include <stdio.h>
#include <stdlib.h>

typedef struct mynode{
    struct mynode* prev;
    int data;
    struct mynode* next;
}*Node;


