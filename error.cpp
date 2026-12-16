#include <stddef.h>
#include <stdio.h>
#include "error.h"


void ReturnValueCheck(struct errorReturn* ret_val)
{
    switch(ret_val -> error)
    {
        case Success:
            break;
        
        case NullStackPointer:
            fprintf(stderr, "Failed to make a pointer at Stack at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;
        
        case NullDataPointer:
            fprintf(stderr, "Failed to make a pointer at Data at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case CantAllocateMemory:
            fprintf(stderr, "Failed to allocate memory at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;
        
        case TheValueOfCapacityIsTooSmall:
            fprintf(stderr, "The Capacity was too small to create a list at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case TheValueOfCapacityIsTooLarge:
            fprintf(stderr, "The Capacity was too large to create a list at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case NoElementsLeft:
            fprintf(stderr, "Nothing left to pop at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;
            
        case  ArgumentsHasntMatched:
            fprintf(stderr, "Wrong input from File at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case CommandHasntMatched:
            fprintf(stderr, "Wronf =) input of command name at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case ValueHasntMatched:
            fprintf(stderr, "Wrong input of value at line %d? in file %s\n", ret_val -> line, ret_val -> file_name);
            break;

        case NullFilePointer:
            fprintf(stderr, "Failed to make a pointer at File at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);
            break;
        
        case NullListPointer:
            fprintf(stderr, "Failed to make a pointer at List at line %d, in file %s", ret_val -> line, ret_val -> file_name);
            break;
        
        case NullIndex:
            fprintf(stderr, "Failed to insert because of the null index value at line %d, in file %s", ret_val -> line, ret_val -> file_name);
            break;

        case TheIndexIsOutOfList:
            fprintf(stderr, "The value of index is out of List size at line %d, in file %s", ret_val -> line, ret_val -> file_name);
            break;

        case ListOverFlow:
            fprintf(stderr, "The List is full at line %d, in file %s", ret_val -> line, ret_val -> file_name);
            break;
            
        case TheValueIsNotInTheList:
            fprintf(stderr, "Failed to find the value in the list at line %d, in file %s", ret_val -> line, ret_val -> file_name);
            break;

        default:
            break;
    }

    return;
}