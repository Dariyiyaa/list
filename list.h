#include <stdio.h>
#include "error.h"

typedef int ListElement;

struct List  
{
    ListElement* data;
    int* next;
    int* prev;
    int free_index;
    int head;
    int tail;
    size_t size;
    size_t capacity;

};


errorReturn ListInit(struct List* list, size_t init_capacity);

errorReturn ListPopFreeIndex(struct List* list, int* index);

errorReturn ListPushFreeIndex(struct List* list, int new_index);

errorReturn ListInsertBeforeIndex(struct List* list, int before_idx, int value);

errorReturn ListInsertAfterIndex(struct List* list, int after_idx, int value);

errorReturn ListDump(struct List* list);

errorReturn ListPushBack(struct List* list, int value);

errorReturn ListPushFront(struct List* list, int value);

errorReturn ListRemoveByValue(struct List* list, int value);

errorReturn ListRemoveByIndex(struct List* list, int idx);

errorReturn ListFind(struct List* list, int* idx, int value);
