#include "game.h"

/* Looks up entry `index` in the string list, then passes the result to Model_Acquire with flag 1. */
void Model_LoadFromList(s32 index, const StrList *names)
{
    const char *name;

    name = StrList_Get(names->data, names->size, index);
    Model_Acquire(name, 1u);
}
