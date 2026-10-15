#include "game.h"

/* Whether a player has input this frame: the player's viewport is in use and follows a unit, and either an
 * input map action bit (15..19) is pressed or an analog trigger is pulled past 0.1. */
s32 Viewport_HasInput(s32 player, Viewport *fallback)
{
    Viewport *viewport;
    Entity *unit;
    InputMap *input_map;
    PadSlot *pad;

    if (player < 0 || player >= VIEWPORT_COUNT) {
        return 0;
    }

    if (g_sceneIsGroup9 == 0) {
        viewport = Viewport_ForPlayer(player, fallback);
        if (viewport == NULL) {
            return 0;
        }
    } else {
        viewport = &g_viewports[player];
    }

    unit = viewport->followed;
    if (unit == NULL) {
        return 0;
    }
    if (unit->ext.b->value_158 == 0) {
        return 0;
    }
    if ((viewport->flags & (VIEWPORT_ACTIVE | VIEWPORT_PLAYER)) == 0) {
        return 0;
    }

    pad = viewport->pad;
    input_map = viewport->input_map;

    /* Action bits 15..19 of the input map. */
    if ((input_map->pressed & 0xf8000u) != 0) {
        return 1;
    }

    /* 0.099999994f is the float constant 0x3dcccccc (0.1 rounded down). */
    if (pad->trigger > 0.099999994f) {
        return 1;
    }
    if (pad->trigger_b > 0.099999994f) {
        return 1;
    }
    return 0;
}
