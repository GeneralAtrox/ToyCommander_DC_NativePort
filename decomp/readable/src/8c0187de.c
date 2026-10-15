#include "game.h"

/* Keeps pool_c's free_hint at the lowest freed tracer: t replaces the hint when there is none or t is lower. */
void Tracer_UpdateFreeHint(Tracer *t)
{
    WorldPool *pool = TRACER_POOL(g_world);

    if (pool->free_hint == NULL || (uintptr_t)t < (uintptr_t)pool->free_hint) {
        pool->free_hint = t;
    }
}
