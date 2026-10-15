#include "game.h"

/* True if value is not below lo and not above hi. Written this way so a NaN counts as inside, like the original. */
static s32 is_in_range(f32 value, f32 lo, f32 hi)
{
    return !(lo > value) && !(value > hi);
}

/* The corners are scanned as 12-byte records (x, y, one more float), not as Vec2s. The fourth record reads
   past the end of the four corners. */
static s32 quad_hits_clip(const f32 *coords)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        const f32 *rec = coords + 3 * i;

        if (is_in_range(rec[0], g_clipMinX, g_clipMaxX) && is_in_range(rec[1], g_clipMinY, g_clipMaxY)) {
            return 1;
        }
    }
    return 0;
}

/* Builds the four corners of the sprite quad, rotated by angle about the sprite centre. If one record lands in the
   clip rectangle, the quad is passed on to Lib_VtxEmitTexQuad. */
void Sprite_DrawQuadRotated(const SpriteInst *sprite, UvRect *uv, s32 angle, ColorRgbF *color, f32 scale, f32 param_b, f32 depth)
{
    Vec2 *quad = g_spriteQuad;
    f32 *coords = (f32 *)quad;
    f32 radius = scale * sprite->size * param_b * 0.5f;
    f32 extent_x = radius * g_screenScaleX;
    f32 extent_y = radius * g_screenScaleY;
    f32 cx = sprite->x;
    f32 cy = sprite->y;
    f32 sin_angle;
    f32 cos_angle;
    f32 cos_x;
    f32 sin_y;
    f32 minus_sin_x;
    f32 cos_y;

    /* The angle is offset by 0x2000 before fsca. */
    sh4_fsca((u32)angle + 0x2000u, &sin_angle, &cos_angle);
    cos_x = cos_angle * extent_x;
    sin_y = sin_angle * extent_y;
    minus_sin_x = -sin_angle * extent_x;
    cos_y = cos_angle * extent_y;

    quad[0].x = cx - cos_x;
    quad[0].y = cy - sin_y;
    quad[1].x = minus_sin_x + cx;
    quad[1].y = cos_y + cy;
    quad[2].x = cx - minus_sin_x;
    quad[2].y = cy - cos_y;
    quad[3].x = cos_x + cx;
    quad[3].y = sin_y + cy;

    if (!quad_hits_clip(coords)) {
        return;
    }
    g_spriteParamB = depth;
    /* The raw call puts sprite->size in the first float argument register (fr4), so that is the z value. */
    Lib_VtxEmitTexQuad(coords, &color->r, &uv->u0, sprite->size);
}
