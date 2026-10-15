#include "game.h"

/* Returns 1 and the sprite's size if the sprite has a texture; otherwise 0 and zero sizes. Each output
 * pointer is optional. */
u32 Lib_SpriteGetSize(LibSprite *sprite, f32 *width, f32 *height)
{
    f32 zero = 0.0f;

    if (sprite != 0 && sprite->texture != 0) {
        if (width != 0) {
            *width = sprite->width;
        }
        if (height != 0) {
            *height = sprite->height;
        }
        return 1;
    }

    if (width != 0) {
        *width = zero;
    }
    if (height != 0) {
        *height = zero;
    }
    return 0;
}
