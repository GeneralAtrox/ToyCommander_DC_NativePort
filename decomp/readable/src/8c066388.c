#include "game.h"

/* True when value lies in [low, high]. Written as !(low > value) and !(value > high) so NaN behaves as in the original. */
static s32 is_within(f32 value, f32 low, f32 high)
{
    return !(low > value) && !(value > high);
}

/* Builds the sprite's four quad corners in g_spriteQuad, then draws the quad if a corner lies in the clip rectangle. */
void Sprite_DrawQuad(const SpriteInst *sprite, UvRect *uv, ColorRgbF *color, f32 scale, f32 param_b, f32 depth)
{
    Vec2 *quad = g_spriteQuad;
    f32 half = scale * sprite->size * 0.5f;
    f32 sin_a;
    f32 cos_a;
    f32 *record;
    s32 i;

    quad[0].x = half * g_screenScaleX;
    quad[0].y = half * g_screenScaleY;

    /* fsca of 0x2000 is 45 degrees. */
    sh4_fsca(0x2000u, &sin_a, &cos_a);
    quad[3].x = cos_a;
    quad[3].y = sin_a;
    quad[1].x = -sin_a;
    quad[1].y = cos_a;

    quad[3].x = cos_a * quad[0].x;
    quad[3].y = sin_a * quad[0].y;
    quad[1].x = -sin_a * quad[0].x;
    quad[1].y = cos_a * quad[0].y;

    quad[0].x = sprite->x - quad[3].x;
    quad[0].y = sprite->y - quad[3].y;
    quad[3].x = quad[3].x + sprite->x;
    quad[3].y = quad[3].y + sprite->y;
    quad[2].x = sprite->x - quad[1].x;
    quad[2].y = sprite->y - quad[1].y;
    quad[1].x = quad[1].x + sprite->x;
    quad[1].y = quad[1].y + sprite->y;

    /* The scan steps 3 floats per record, so it reads (x, y) at floats 0, 3, 6 and 9. */
    record = (f32 *)quad;
    for (i = 0; i < 4; i++) {
        if (is_within(record[0], g_clipMinX, g_clipMaxX) && is_within(record[1], g_clipMinY, g_clipMaxY)) {
            g_spriteParamB = param_b;
            Lib_VtxEmitTexQuad((const f32 *)quad, (const f32 *)color, (const f32 *)uv, depth);
            return;
        }
        record += 3;
    }
}
