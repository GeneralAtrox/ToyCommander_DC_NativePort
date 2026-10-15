#include "game.h"

/* Maps the whole texture to UV (0,0)-(1,1) and stores its reciprocal size. */
void SpriteUv_Set(f32 width, f32 height, SpriteUv *out)
{
    out->inv_width = 1.0f / width;
    out->inv_height = 1.0f / height;

    out->u0 = 0.0f;
    out->v0 = 0.0f;
    out->u1 = 1.0f;
    out->v1 = 1.0f;
}
