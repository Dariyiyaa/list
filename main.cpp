#include <stdio.h>
#include "list.h"

#define INIT_SIZE 64

int main()
{
    struct List lst = {};
    struct errorReturn ret_val = {};

    ReturnValueCheck(&(ret_val =  ListInit(&lst, INIT_SIZE)));

    ListDump(&lst);

    ReturnValueCheck(&(ret_val = ListPushFront(&lst, 67)));
    ReturnValueCheck(&(ret_val = ListPushFront(&lst, 68)));
    
    ReturnValueCheck(&(ret_val = ListPushBack(&lst, 66)));

    ReturnValueCheck(&(ret_val = ListRemoveByValue(&lst, 67)));

    ReturnValueCheck(&(ret_val = ListInsertBeforeIndex(&lst, 3, 92)));
    
    ReturnValueCheck(&(ret_val = ListInsertBeforeIndex(&lst, 2, 92)));
    
    ReturnValueCheck(&(ret_val = ListInsertAfterIndex(&lst, 3, 92)));
    ListDump(&lst);
    
}