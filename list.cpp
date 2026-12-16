#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "list.h"
#include "error.h"


#define POISON_VALUE INT_MIN

#define ALLOCATION_CHECK(data_pointer)                  \
    if(data_pointer == NULL)                            \
    {                                                   \      
        CREATE_RETURNING_VALUE(CantAllocateMemory)      \
    }                                                   \
\

#define LIST_POINTERS_CHECK()                                                       \
    if(list -> data == NULL || list -> prev == NULL || list -> next == NULL)        \
    {                                                                               \
        CREATE_RETURNING_VALUE(NullDataPointer)                                     \
    }                                                                               \
\


errorReturn ListInit(struct List* list, size_t init_capacity)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    if(init_capacity < 2)
    {
        CREATE_RETURNING_VALUE(TheValueOfCapacityIsTooSmall)
    }
    
    if(init_capacity > INT_MAX)
    {
        CREATE_RETURNING_VALUE(TheValueOfCapacityIsTooLarge)
    }

    list -> data = (int*)calloc(init_capacity, sizeof(int));
    ALLOCATION_CHECK(list -> data)

    list -> next = (int*)calloc(init_capacity, sizeof(int));
    ALLOCATION_CHECK(list -> next)

    list -> prev = (int*)calloc(init_capacity, sizeof(int));
    ALLOCATION_CHECK(list -> prev)

    for(size_t i = 0; i < init_capacity - 1; i++)
    {
        list -> data[i] = POISON_VALUE;
        list -> next[i] = (int)i+1;
    }

    list -> next[0] = 0;
    list -> prev[0] = 0;

    list -> head = 0;
    list -> tail = 0;

    list -> capacity = init_capacity;
    list -> size = 0;

    list -> free_index = 1;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListPopFreeIndex(struct List* list, int* index)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }
    
    LIST_POINTERS_CHECK()

    if(list -> free_index == 0)
    {
        CREATE_RETURNING_VALUE(ListOverFlow);
    }

    *index = list -> free_index;  
    
    list -> free_index = list -> next[*index];

    list -> next[*index] = 0;
    list -> prev[*index] = 0;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListPushFreeIndex(struct List* list, int new_index)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

    list -> next[new_index]     = list -> free_index;
    list -> free_index          = new_index;

    list -> data[new_index]     = POISON_VALUE;
    list -> prev[new_index]     = 0;     

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListInsertBeforeIndex(struct List* list, int before_idx, int value)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()
    
    if(before_idx <= 0)
    {
        CREATE_RETURNING_VALUE(NullIndex)
    }

    if(list -> data[before_idx] == POISON_VALUE)
    {
        CREATE_RETURNING_VALUE(TheIndexIsOutOfList)
    }

    int free_idx = 0;
    
	struct errorReturn ret_val_inside_func = ListPopFreeIndex(list, &free_idx);
	if(ret_val_inside_func.error != Success)
	{
		CREATE_RETURNING_VALUE(ret_val_inside_func.error)
	}

	
	list -> data[free_idx] = value;
	list -> next[free_idx] = before_idx;
	list -> prev[free_idx] = list -> prev[before_idx];

	if(list -> prev[before_idx] == 0)
	{
		list -> head = free_idx;
	}
	else
	{
		list -> next[list -> prev[before_idx]] = free_idx;	
	}
	
	list -> prev[before_idx] = free_idx;

    list -> size++;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListInsertAfterIndex(struct List* list, int after_idx, int value)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

    if(after_idx <= 0)
    {
        CREATE_RETURNING_VALUE(NullIndex)
    }

	if(list ->  data[after_idx] == POISON_VALUE)
	{
		CREATE_RETURNING_VALUE(TheIndexIsOutOfList)
	}

	int free_idx = 0;

	struct errorReturn ret_val_inside_func = ListPopFreeIndex(list, &free_idx);
	if(ret_val_inside_func.error != Success)
	{
		CREATE_RETURNING_VALUE(ret_val_inside_func.error)
	}

	list -> data[free_idx] = value;
	list -> prev[free_idx] = after_idx;
	list -> next[free_idx] = list -> next[after_idx];

	if(list -> next[after_idx] == 0)
	{
		list -> tail = free_idx;
	}
	else
	{
		list -> prev[list -> next[after_idx]] = free_idx;	
	}
	
	list -> next[after_idx] = free_idx;

    list -> size++;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListPushBack(struct List* list, int value)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

    int free_idx = 0;

    struct errorReturn ret_val_inside_func = ListPopFreeIndex(list, &free_idx);
    if(ret_val_inside_func.error != Success)
    {
        CREATE_RETURNING_VALUE(ret_val_inside_func.error)
    }

    list -> data[free_idx] = value;
    list -> prev[free_idx] = list -> tail;

    if(list -> prev[free_idx] != 0)
    {
        list -> next[list -> prev[free_idx]] = free_idx;
    }

    list -> next[free_idx] = 0;

	if(list -> tail == 0)
    {
        list -> head = free_idx;
    }
	
    list -> tail = free_idx;

    list -> size++;

    CREATE_RETURNING_VALUE(Success)
}


errorReturn ListPushFront(struct List* list, int value)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

    int free_idx = 0;

    struct errorReturn ret_val_inside_func = ListPopFreeIndex(list, &free_idx);

    if(ret_val_inside_func.error != Success)
    {
        CREATE_RETURNING_VALUE(ret_val_inside_func.error)
    }

    list -> data[free_idx] = value;
	list -> next[free_idx] = list -> head;

	if(list -> next[free_idx] != 0)
	{
		list -> prev[list -> next[free_idx]] = free_idx;
	}

	list -> prev[free_idx] = 0;
  
	if(list -> head == 0)
    {
        list -> tail = free_idx;
    }
	
    list -> head = free_idx;

    list -> size++; 

    CREATE_RETURNING_VALUE(Success)

}


errorReturn ListRemoveByIndex(struct List* list, int idx)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

    if(idx == 0)
    {
        CREATE_RETURNING_VALUE(NullIndex)
    }

    if(idx <0 || (size_t)idx >= list -> capacity || list -> data[idx] == POISON_VALUE)
    {
        CREATE_RETURNING_VALUE(TheIndexIsOutOfList)
    }

    list -> data[idx] = POISON_VALUE;

    if(list -> prev[idx] != 0)
    {    
        list -> next[list -> prev[idx]] = list -> next[idx];
    }
	else
	{
		list -> head = list -> next[idx];
	}
	
	if(list -> next[idx] != 0)
	{	
	    list -> prev[list -> next[idx]] = list -> prev[idx];
	}
	else
	{
		list -> tail = list -> prev[idx];
	}

    list -> next[idx] = list -> free_index;
    list -> prev[idx] = 0;
    list -> free_index = idx;

    list -> size--;

    CREATE_RETURNING_VALUE(Success)

} 

errorReturn ListRemoveByValue(struct List* list, int value)
{
    if(list == NULL)
    {
        CREATE_RETURNING_VALUE(NullListPointer)
    }

    LIST_POINTERS_CHECK()

	int idx = 0;
	struct errorReturn ret_val_inside_func = ListFind(list, &idx, value);
	if(ret_val_inside_func.error != Success)
	{
		CREATE_RETURNING_VALUE(ret_val_inside_func.error)
	}

	ret_val_inside_func = ListRemoveByIndex(list, idx);
	if(ret_val_inside_func.error != Success)
	{
		CREATE_RETURNING_VALUE(ret_val_inside_func.error)
	}

    CREATE_RETURNING_VALUE(Success)
}

errorReturn ListFind(struct List* list, int* idx, int value)
{
	for(int i = list -> head; i != 0; i = list -> next[i])
	{
		if(list -> data[i] == value)
		{
			*idx = i;
			CREATE_RETURNING_VALUE(Success)
		}
	}

	CREATE_RETURNING_VALUE(TheValueIsNotInTheList)
}
