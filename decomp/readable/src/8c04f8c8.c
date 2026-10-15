#include "game.h"

/* Allocates a StrList header and stores the string table pointer and its byte size in it. */
StrList *StrList_Create(const char *data, s32 size)
{
    StrList *list = (StrList *)Mem_AllocAligned(8u);

    list->size = size;
    list->data = data;

    return list;
}
