#include "game.h"

/* Sets the registers the caller reads after this function returns. r6 is always the mine flag, r7 is handed back
 * as it was at entry, and r11..r13 are restored to their entry values. */
static void Projectile_Free_SetExitRegs(u32 r5, u32 r7, u32 entryR11, u32 entryR12, u32 entryR13)
{
    sh4_set_r(5, r5);
    sh4_set_r(6, PROJECTILE_MINE);
    sh4_set_r(7, r7);
    sh4_set_r(11, entryR11);
    sh4_set_r(12, entryR12);
    sh4_set_r(13, entryR13);
}

/* Unlinks p from the world's in-use projectile list and returns it to the pool. Returns the item that followed p
 * (or NULL when p is not in the list). The grid remove callback is called with the old free hint and the mine flag. */
Projectile *Projectile_Free(Projectile *p)
{
    u32 entryR11 = sh4_r(11);
    u32 entryR12 = sh4_r(12);
    u32 entryR13 = sh4_r(13);
    u32 callbackArg3 = sh4_r(7);
    GameWorld *world = g_world;
    WorldPool *pool = PROJECTILE_POOL(world);
    Projectile **link = (Projectile **)&pool->active;
    Projectile *node = (Projectile *)pool->active;
    Projectile *freeHint;

    while (node != NULL && node != p) {
        link = &node->next;
        node = node->next;
    }
    if (node == NULL) {
        Projectile_Free_SetExitRegs(0u, callbackArg3, entryR11, entryR12, entryR13);
        return NULL;
    }

    *link = node->next;
    if ((node->flags & PROJECTILE_MINE) != 0u) {
        PROJECTILE_MINE_COUNT(world) -= 1u;
    }

    node->flags = 0u;
    node->next = NULL;
    node->unknown_03c = 0u;

    freeHint = (Projectile *)pool->free_hint;
    if (freeHint == NULL || node < freeHint) {
        pool->free_hint = node;
    }

    sh4_set_r(4, (u32)(uintptr_t)&node->grid);
    sh4_set_r(5, (u32)(uintptr_t)freeHint);
    sh4_set_r(6, PROJECTILE_MINE);
    sh4_set_r(11, (u32)(uintptr_t)link);
    sh4_set_r(12, (u32)(uintptr_t)&g_world);
    sh4_set_r(13, (u32)(uintptr_t)node);
    ((void (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))node->grid.remove)(
        (u32)(uintptr_t)&node->grid, (u32)(uintptr_t)freeHint, PROJECTILE_MINE, callbackArg3,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    world = g_world;
    pool = PROJECTILE_POOL(world);
    pool->used -= 1;
    Projectile_Free_SetExitRegs((u32)(uintptr_t)freeHint, callbackArg3, entryR11, entryR12, entryR13);
    return *link;
}
