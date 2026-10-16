#include "game.h"

/* Passes the sprite and its draw position (x, y, z) to the sprite draw routine through a small stack frame. */
void Lib_SpriteDrawAt(LibSprite *sprite, f32 x, f32 y, f32 z)
{
    struct {
        u32 reserved;
        f32 x;
        f32 y;
        f32 z;
        u32 saved_pr;
    } frame;

    frame.saved_pr = 0u;
    frame.x = x;
    frame.y = y;
    frame.z = z;

    sh4_set_r(14, sh4_r(14));
    Lib_SpriteDraw((LibSprite *)sprite, (const TaVertexPos *)(uintptr_t)((s32)(uintptr_t)&frame));
}
