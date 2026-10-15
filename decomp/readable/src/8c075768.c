#include "game.h"

/* Writes one colour-tagged vertex record (rgb, position, end marker) to the
 * vertex stream frame at r14. */
void Lib_VtxEmitColorF(const f32 *pos, const f32 *rgb)
{
    f32 spriteParam;
    u32 frame;
    f32 red;
    f32 green;
    f32 blue;
    f32 posA;
    f32 posB;
    f32 posC;
    f32 *slot;

    spriteParam = g_spriteParamB;
    sh4_set_fr(4, spriteParam);

    frame = sh4_r(14) + 0x20u;
    sh4_set_r(14, frame);

    red = rgb[0];
    sh4_set_fr(5, red);
    green = rgb[1];
    sh4_set_fr(6, green);
    blue = rgb[2];
    sh4_set_fr(7, blue);

    posA = pos[1];
    sh4_set_fr(1, posA);
    posB = pos[2];
    sh4_set_fr(2, posB);
    posC = pos[3];
    sh4_set_fr(3, posC);

    sh4_fschg();

    slot = (f32 *)(uintptr_t)(frame - 8u);
    slot[0] = green;
    slot[1] = blue;
    slot = (f32 *)(uintptr_t)(frame - 16u);
    slot[0] = spriteParam;
    slot[1] = red;
    slot = (f32 *)(uintptr_t)(frame - 24u);
    slot[0] = posB;
    slot[1] = posC;

    sh4_fschg();

    slot = (f32 *)(uintptr_t)(frame - 28u);
    slot[0] = posA;
    *(u32 *)(uintptr_t)(frame - 32u) = 0xe0000000u;
}
