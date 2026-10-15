#include "game.h"

/* Stores e at *tail, ends the list at *next, counts one more entry in *count, and returns next. */
Entity **EntityList_Append(Entity **tail, Entity **next, Entity *e, s32 *count)
{
    *tail = e;
    *next = NULL;
    *count = *count + 1;
    return next;
}
