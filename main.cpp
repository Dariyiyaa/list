#include <stdio.h>
#include "list.h"

#define INIT_SIZE 64

int main()
{
    struct List lst = {};

    ListInit(&lst, INIT_SIZE);
    
}