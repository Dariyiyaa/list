#include <stdio.h>

typedef int ListElelment;

struct List  
{
    ListElelment* data;
    int* next;
    int* prev;
    int* free_indexes;
    int head;
    int tail;
    size_t size;
    size_t capacity;

};


