#include "game.h"

/* Frees the StrList block that was allocated for the list. */
void StrList_Free(StrList *list)
{
    Mem_FreeAligned((void *)list);
}
