#include "game.h"

/* Viewport_ForPlayer is called with the player in the first argument register and the fallback in the second
 * (as the original code does); game.h lists the parameters the other way round, so call it through a pointer
 * of the register order. */
static Viewport *Viewport_FindForPlayer(s32 player, Viewport *fallback)
{
    Viewport *(*find)(s32, Viewport *);

    find = (Viewport *(*)(s32, Viewport *))Viewport_ForPlayer;
    return find(player, fallback);
}

/* The value_84 of the entity a viewport follows. In a group 9 scene the player's own g_viewports slot is used,
 * otherwise the viewport Viewport_FindForPlayer finds (or the fallback). */
u32 Viewport_GetFollowed84(s32 player, Viewport *fallback)
{
    Viewport *view;
    Entity *followed;

    if (g_sceneIsGroup9 == 0) {
        view = Viewport_FindForPlayer(player, fallback);
        followed = VIEWPORT_ENTITY(view);
        if (followed == NULL) {
            return 0;
        }
        return followed->value_84;
    }

    if (player < 0) {
        return 0;
    }
    if (player >= VIEWPORT_COUNT) {
        return 0;
    }
    view = &g_viewports[player];
    if ((view->flags & VIEWPORT_ACTIVE) == 0) {
        return 0;
    }
    followed = VIEWPORT_ENTITY(view);
    return followed->value_84;
}
