#include <stdio.h>
#include "error.h"
#include "list.h"

errorReturn ListDump(struct List* list, struct errorReturn* ret_val)
{
    FILE* dump_file = fopen("dump.txt", "w");

    fprintf(dump_file, "+-+-- LIST DEBUG DUMP --+-+ <3\n");
    fprintf(dump_file, "Called at line %d, in file %s\n", ret_val -> line, ret_val -> file_name);

    fprintf(dump_file, "DATA SIZE: %d\n", list -> size);
    fprintf(dump_file, "DATA CAPACITY: %d\n", list -> capacity);
    
    fprintf(dump_file, "DATA POINTER && DATA ELEMENTS\n");
    fprintf(dump_file, "%llu", list -> data);


    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "%d\t", list -> data[i]);
    }
    fprintf(dump_file, "%c", '\n');


    fprintf(dump_file, "NEXT POINTER && NEXT INDEXES\n");
    
    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "%d\t", list -> next[i]);
    }
    fprintf(dump_file, "%c", '\n');


    
    fprintf(dump_file, "PREV POINTER && NEXT INDEXES\n");
    
    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "%d\t", list -> prev[i]);
    }
    fprintf(dump_file, "%c", '\n');

    fprintf(dump_file, "END OF FUMP-+--++-------<3\n");
    
}