#include <stdio.h>
#include "error.h"
#include "list.h"

errorReturn ListDump(struct List* list)
{
    FILE* dump_file = fopen("dump.txt", "w");
    if(dump_file == NULL)
    {
        fprintf(stderr, "From dump file\n");
        CREATE_RETURNING_VALUE(NullFilePointer)
    }

    fprintf(dump_file, "LIST DEBUG DUMP +---+----++-----+-+--+------+-+ <3\n");
    fprintf(dump_file, "\n");

    fprintf(dump_file, "HEAD: %d\n", list -> head);
    fprintf(dump_file, "TAIL: %d\n", list -> tail);
    fprintf(dump_file, "FREE INDEX: %d\n", list -> free_index);

    fprintf(dump_file, "DATA SIZE: %lld\n", list -> size);
    fprintf(dump_file, "DATA CAPACITY: %lld\n", list -> capacity);
    
    fprintf(dump_file, "INDEXES\n");

    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "|%-5c %-15lld %-5c|", ' ', i, ' ');
    }
    putc('\n', dump_file);

    fprintf(dump_file, "DATA POINTER && DATA ELEMENTS\n");

    fprintf(dump_file, "%p\n", list -> data);


    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "|%-5c %-15d %-5c|", ' ', list -> data[i], ' ');
    }
    fprintf(dump_file, "%c", '\n');


    fprintf(dump_file, "NEXT POINTER && NEXT INDEXES\n");
    
    fprintf(dump_file, "%p\n", list -> next);

    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "|%-5c %-15d %-5c|", ' ', list -> next[i], ' ');
    }
    fprintf(dump_file, "%c", '\n');


    
    fprintf(dump_file, "PREV POINTER && PREV INDEXES\n");
    
    fprintf(dump_file, "%p\n", list -> prev);

    for(size_t i = 0; i < list -> capacity; i++)
    {
        fprintf(dump_file, "|%-5c %-15d %-5c|", ' ', list -> prev[i], ' ');
    }
    fprintf(dump_file, "%c", '\n');

    fprintf(dump_file, "\n");
    fprintf(dump_file, "END OF DUMP-+--++-------<3\n");

    fclose(dump_file);
    
    CREATE_RETURNING_VALUE(Success)
}