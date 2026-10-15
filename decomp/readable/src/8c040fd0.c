#include "game.h"

/* The font with the 1-based id font_id, from the shared world when the id has RES_SHARED_ID set. */
TextFont *World_GetFont(s32 font_id)
{
    u32 index = (u32)font_id - 1u;
    GameWorld *world;
    TextFont **fonts;

    if ((index & RES_SHARED_ID) != 0) {
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }

    /* Only the low 30 bits pick the entry (the table is indexed by 4-byte slots). */
    fonts = WORLD_FONTS(world);
    return fonts[index & 0x3fffffffu];
}
