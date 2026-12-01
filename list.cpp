#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include "error.h"

//TOGO check if dubl

#define POISON_VALUE 0x6767676767

#define ALLOCATION_CHECK(data_pointer)              \
    if(data_pointer == NULL)                        \
    {                                               \       
        CREATE_RETURNING_VALUE(CantAllocateMemory)  \
    }                                               \
\

#define LIST_POINTERS_CHECK()                                                       \
    if(list -> data == NULL || list -> prev == NULL || list -> next == NULL)        \
    {                                                                               \
        CREATE_RETURNING_VALUE(NullDataPointer)                                     \
    }                                                                               \
\

errorReturn ListInit(struct List* list, int InitSize)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }


    list -> data = (int*)calloc(InitSize, sizeof(int));
    ALLOCATION_CHECK(list -> data)

    list -> next = (int*)calloc(InitSize, sizeof(int));
    ALLOCATION_CHECK(list -> next)

    list -> prev = (int*)calloc(InitSize, sizeof(int));
    ALLOCATION_CHECK(list -> prev)

    list -> free_indexes = (int*)calloc(InitSize, sizeof(int));
    ALLOCATION_CHECK(list -> free_indexes)


    for(size_t i = 0; i < InitSize; i++)
    {
        list -> data[i] = POISON_VALUE;
    }

    for(size_t i = 0; i < InitSize - 1; i++)
    {
        list -> free_indexes[i] = i + 1;
    }


    list -> head = -1;
    list -> tail = -1;

    list -> capacity = InitSize;
    list -> size = 0;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn PopFreeIndex(struct List* list, int* index)
{
    LIST_POINTERS_CHECK()

    *index = list -> free_indexes[0];
    
    for(size_t i = 0; i < list -> capacity - list -> size; i++)
    {
        list -> free_indexes[i] = list -> free_indexes[i + 1];
    }

    list -> free_indexes[list -> capacity - list -> size] = -1; 

    //TODO changeble size?? размер свободеных индексов должен зависеть от заполненности списка
    
    CREATE_RETURNING_VALUE(Success)
}

errorReturn PushFreeIndex(struct List* list, int free_index)
{
    LIST_POINTERS_CHECK()

    list -> free_indexes[list -> capacity - list -> size] = free_index;

    CREATE_RETURNING_VALUE(Success)
} 




errorReturn ReturnValueByNumber(struct List* list, int el_number, int* res_value)
{
    //есть ли добавленный эл с таким номером?

    LIST_POINTERS_CHECK()

    int el_by_number = list -> data[list -> prev[0]];

    for(size_t i = 0; i < el_number; i++)
    {
        el_by_number = list -> data[list -> next[]];
    }

    *res_value = el_by_number;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn GetIndexOfElement(struct List* list, int element, int* el_index)
{
    for(size_t i = 0; i < list -> size; i++)
    {
        if(list -> data[i] == element)
        {
            *el_index = i;
            CREATE_RETURNING_VALUE(Success)
        }
    }



}


errorReturn RemoveFromList(struct List* list, int el_remove)
{
    LIST_POINTERS_CHECK()

    int index_remove = GetIndexOfElement(list, el_remove);

    list -> data[index_remove] = 0;
    list -> next[list -> prev[index_remove]] = 0;
    list -> prev[list -> next[index_remove]] = 0;

    int free_index = GetIndexOfElement(list, 0);
    list -> free_indexes[free_index];



}


errorReturn AddBeforeElement()
{}

errorReturn AddAfterElement()
{}