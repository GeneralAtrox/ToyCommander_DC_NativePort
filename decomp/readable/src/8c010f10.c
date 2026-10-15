#include "game.h"

/* Removes the world object at obj from the object list of the current world, clears its in-use flag, and runs
 * its grid remove callback. Returns the object after it in the list, or NULL if it is not in the list. */
WorldObject *World_FreeObject(WorldObject *obj)
{
    WorldPool *pool = &WORLD_MEMORY(g_world)->objects;
    WorldObject *prev = NULL;
    WorldObject *node = (WorldObject *)pool->active;
    WorldObject *next;
    u32 oldFreeHint;

    while (node != NULL) {
        if (node == obj) {
            next = node->next;
            if (prev == NULL) {
                pool->active = next;
            } else {
                prev->next = next;
            }
            node->in_use = 0;
            node->next = NULL;

            /* The free hint is the lowest freed slot. */
            oldFreeHint = (u32)(uintptr_t)pool->free_hint;
            if (oldFreeHint == 0 || (u32)(uintptr_t)node < oldFreeHint) {
                pool->free_hint = node;
            }

            /* The remove callback takes one argument; the original also passes the old free hint in the
             * second argument register, and the check compares it. */
            ((void (*)(GridNode *, u32))node->grid.remove)(&node->grid, oldFreeHint);

            /* The callback may have changed g_world, so the count is taken from the current world. */
            WORLD_MEMORY(g_world)->objects.used -= 1;

            /* Read the link back: the callback may have changed it. */
            if (prev == NULL) {
                return (WorldObject *)pool->active;
            }
            return prev->next;
        }

        prev = node;
        node = node->next;
    }

    return NULL;
}
