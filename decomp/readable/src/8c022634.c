#include "game.h"

/* Loads the sprite's texture. Returns 1 if the texture was found and the sprite
 * header was set up, 0 otherwise. */
s32 OverlaySprite_Init(OverlaySprite *sprite, s32 texture_id)
{
    SpriteTexture *texture;

    if (texture_id < 1) {
        return 0;
    }
    texture = Texture_Get((u32)texture_id);
    if (!texture) {
        return 0;
    }
    sprite->texture = texture;
    PvrHeader_InitSprite(&sprite->header, 0, 0, 0);
    return 1;
}
