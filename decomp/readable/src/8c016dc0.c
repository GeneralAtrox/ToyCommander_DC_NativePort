#include "game.h"

/* Unlinks p from the world's in-use projectile list and returns it to the pool. Returns the item that followed p
 * (or NULL when p is not in the list). The grid remove callback is called with the old free hint and the mine flag. */
Projectile *Projectile_Free(Projectile *p)
{
    GameWorld *world = g_world;
    WorldPool *pool = PROJECTILE_POOL(world);
    Projectile **link = (Projectile **)&pool->active;
    Projectile *node = (Projectile *)pool->active;
    Projectile *next;
    Projectile *freeHint;

    if (node == NULL) {
        return NULL;
    }
    while (node != p) {
        link = &node->next;
        node = node->next;
        if (node == NULL) {
            return NULL;
        }
    }

    next = node->next;
    *link = next;
    if ((node->flags & PROJECTILE_MINE) != 0u) {
        PROJECTILE_MINE_COUNT(world) -= 1;
    }

    node->flags = 0u;
    node->next = NULL;
    node->unknown_03c = 0u;

    freeHint = (Projectile *)pool->free_hint;
    if (freeHint == NULL || node < freeHint) {
        pool->free_hint = node;
    }

    ((void (*)(u32, u32, u32))node->grid.remove)((u32)(uintptr_t)&node->grid,
                                                  (u32)(uintptr_t)freeHint,
                                                  PROJECTILE_MINE);

    world = g_world;
    pool = PROJECTILE_POOL(world);
    pool->used -= 1;
    return *link;
}
