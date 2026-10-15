#include "game.h"

/* The texture at index in a table. The address is computed in 32 bits, so it wraps as the SH4's does. */
static SpriteTexture *Texture_At(SpriteTexture *table, u32 index)
{
    u32 table_addr = (u32)(uintptr_t)table;

    return (SpriteTexture *)(uintptr_t)(table_addr + index * (u32)sizeof(SpriteTexture));
}

/* Looks up a texture id (TEXTURE_ID_*): bit 29 selects g_sysTextures, bit 30 g_sharedWorld, else g_levelWorld.
 * A missing texture (width 0) is reported on g_errorStream and gives NULL; system textures are not checked. */
SpriteTexture *Texture_Get(u32 texture_id)
{
    SpriteTexture *table;
    SpriteTexture *texture;
    GameWorld *world;
    u32 index;

    if (texture_id == TEXTURE_ID_CURRENT) {
        return g_currentTexture;
    }
    if (texture_id == TEXTURE_ID_NONE) {
        return NULL;
    }

    if ((texture_id & TEXTURE_ID_TABLE_C) != 0) {
        index = (texture_id - 1u) & ~TEXTURE_ID_TABLE_C;
        table = g_sysTextures;
        return Texture_At(table, index);
    }

    index = texture_id - 1u;
    if ((index & TEXTURE_ID_TABLE_B) != 0) {
        index &= ~TEXTURE_ID_TABLE_B;
        world = &g_sharedWorld;
    } else {
        world = &g_levelWorld;
    }

    table = world->textures;
    texture = Texture_At(table, index);
    if (texture->width == 0.0f) {
        Debug_Alert(g_errorStream, g_strNullTexture, 0u, 0);
        return NULL;
    }
    return texture;
}
