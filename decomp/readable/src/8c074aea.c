#include "game.h"

/* Sets the sprite's pivot from the requested x, y and the alignment flags. Alignment moves the point inside the
 * sprite's size, and the result is clamped to 0 .. size - 1. A sprite without a texture gets a zero pivot. */
void Lib_SpriteSetPivot(LibSprite *sprite, u32 alignFlags, f32 x, f32 y)
{
    f32 width;
    f32 height;

    if (sprite == NULL) {
        return;
    }

    if (sprite->texture == NULL) {
        sprite->pivotX = 0.0f;
        sprite->pivotY = 0.0f;
        return;
    }

    Lib_SpriteGetSize(sprite, &width, &height);

    /* Only the exact flag counts: centre alone shifts by half the width, right alone mirrors x. */
    if ((alignFlags & 0xdu) == LIB_SPRITE_ALIGN_CENTER_X) {
        x = sh4_fmac(0.5f, width, x);
    } else if ((alignFlags & 0xdu) == LIB_SPRITE_ALIGN_RIGHT) {
        x = width - x;
    }

    /* Likewise centre-y shifts by half the height, bottom mirrors y. */
    if ((alignFlags & 0x32u) == LIB_SPRITE_ALIGN_CENTER_Y) {
        y = sh4_fmac(0.5f, height, y);
    } else if ((alignFlags & 0x32u) == LIB_SPRITE_ALIGN_BOTTOM) {
        y = height - y;
    }

    if (x < 0.0f) {
        x = 0.0f;
    }
    if (x > width - 1.0f) {
        x = width - 1.0f;
    }

    if (y < 0.0f) {
        y = 0.0f;
    }
    if (y > height - 1.0f) {
        y = height - 1.0f;
    }

    sprite->pivotX = x;
    sprite->pivotY = y;
}
