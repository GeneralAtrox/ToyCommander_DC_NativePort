#include "game.h"

/* An entity that is not halted is running. Outside group 9 a halted entity is taken out of the grid and loses
 * its per-frame functions. */
s32 Entity_IsRunning(Entity *e)
{
    if ((e->state_flags & ENTITY_STATE_HALTED) == 0) {
        return 1;
    }
    if (g_sceneIsGroup9 != 0) {
        return 0;
    }
    e->grid.remove(&e->grid);
    e->kind_fn = NULL;
    e->frame_fn = NULL;
    return 0;
}
