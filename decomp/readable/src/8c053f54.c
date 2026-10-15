#include "game.h"

/* Makes head the current light list and returns the previous one. */
Light *Light_SetList(Light *head)
{
    Light *previous = g_lightList;

    g_lightList = head;
    return previous;
}
