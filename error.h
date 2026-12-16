#ifndef ERROR

#define ERROR

#include <stdio.h>
#include "stddef.h"



void ReturnValueCheck(struct errorReturn* ret_val);


#define CREATE_RETURNING_VALUE(errorCode){  \
    struct errorReturn ret_val = {};        \
    ret_val.error = errorCode;              \
    ret_val.line = __LINE__;                \
    ret_val.file_name = __FILE_NAME__;      \
    return ret_val;                         \
                                            \
}


enum Error
{
    //StackErrors

    Success                         =   0,
    NullStackPointer                =   1,
    NullDataPointer                 =   2,
    CantAllocateMemory              =   3,
    TheValueOfCapacityIsTooSmall    =   4, 
    NoElementsLeft                  =   5,
    TheValueOfCapacityIsTooLarge    =   6,


    //FileErrors

    ArgumentsHasntMatched           =   7,
    CommandHasntMatched             =   8,
    ValueHasntMatched               =   9,
    NullFilePointer                 =   10,

    //ListErrors

    NullListPointer                 =   11,
    NullIndex                       =   12,
    TheIndexIsOutOfList             =   13,
    ListOverFlow                    =   14,
    TheValueIsNotInTheList          =   15,

};


struct errorReturn
{
    Error error;
    int line;
    const char* file_name;
};


#endif