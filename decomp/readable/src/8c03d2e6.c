#include "game.h"

/* game.h declares Viewport_ForPlayer as (fallback, player), but the original passes the player index first. */
static Viewport *Viewport_ForPlayerIndex(s32 player, Viewport *fallback)
{
    return ((Viewport *(*)(s32, Viewport *))Viewport_ForPlayer)(player, fallback);
}

/* Adds e to its player's viewport unit list, keeping the list in ascending order of value_148. */
void Viewport_AddSortedEntity(Entity *e, Viewport *fallback)
{
    EntityExtB *ext = e->ext.b;
    s32 player = UNIT_PLAYER_INDEX(ENTITY_UNIT(e));
    Viewport *vp;
    s32 count;
    s32 index;

    if (g_sceneIsGroup9 == 0u) {
        vp = Viewport_ForPlayerIndex(player, fallback);
    } else {
        vp = &g_viewports[player];
    }

    count = vp->unit_count;
    index = 0;
    while (index < count && ext->value_148 >= vp->units[index]->ext.b->value_148) {
        index++;
    }

    if (index < count) {
        memmove(&vp->units[index + 1], &vp->units[index],
                (u32)(count - index) * (u32)sizeof(vp->units[0]));
    }

    vp->units[index] = e;
    vp->unit_count = count + 1;
}
