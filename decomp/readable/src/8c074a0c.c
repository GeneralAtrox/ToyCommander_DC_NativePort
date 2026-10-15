#include "game.h"

/* Fills a sprite (allocated when sprite is NULL) with its UV rectangle, size, pivot, colour and texture, and
 * builds its PowerVR polygon header. Returns the sprite, or NULL when the allocation fails. */
LibSprite *Lib_SpriteInit(LibSprite *sprite, SpriteTexture *texture, u32 argb, f32 u0, f32 v0, f32 u1, f32 v1, f32 width, f32 height, f32 pivotX, f32 pivotY)
{
    SpriteUv uv;

    if (sprite == NULL) {
        sprite = (LibSprite *)Mem_AllocAligned(0x38u);
        if (sprite == NULL) {
            return NULL;
        }
    }

    SpriteUv_Set(width, height, &uv);

    sprite->u0 = u0 + uv.u0;
    sprite->v0 = v0 + uv.v0;
    sprite->u1 = u1 + uv.u0;
    sprite->v1 = v1 + uv.v0;
    sprite->width = width;
    sprite->height = height;
    sprite->pivotX = pivotX;
    sprite->pivotY = pivotY;
    sprite->argb = argb;
    sprite->texture = texture;

    if (texture != NULL && texture->has_alpha != 0u) {
        PvrHeader_InitTexturedAlpha((PvrPolyHeader *)sprite->renderState, texture);
    } else {
        PvrHeader_InitTextured((PvrPolyHeader *)sprite->renderState, texture);
    }

    return sprite;
}
