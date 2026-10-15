#include "game.h"

/* Unlinks t from the world's active tracer list, marks it free and updates the pool's free hint and use count.
 * Returns the tracer that took t's place in the list, or NULL when t is not in the list. */
Tracer *Tracer_Free(Tracer *t)
{
    WorldPool *pool = TRACER_POOL(g_world);
    Tracer *prev = NULL;
    Tracer *cur = (Tracer *)pool->active;

    while (cur != NULL) {
        if (cur == t) {
            Tracer *next = cur->next;

            if (prev == NULL) {
                pool->active = next;
            } else {
                prev->next = next;
            }
            cur->flags = 0;
            cur->next = NULL;

            Tracer_UpdateFreeHint(cur);
            TRACER_POOL(g_world)->used--;

            if (prev == NULL) {
                return (Tracer *)pool->active;
            }
            return prev->next;
        }
        prev = cur;
        cur = cur->next;
    }
    return NULL;
}
