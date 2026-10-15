#include "game.h"

/* Unlinks light from the g_lightList; does nothing if it is not in the list. */
void Light_RemoveFromList(Light *light)
{
    Light *prev = NULL;
    Light *cur = g_lightList;

    while (cur != NULL) {
        if (cur == light) {
            if (prev == NULL) {
                g_lightList = cur->next;
            } else {
                prev->next = cur->next;
            }
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}
