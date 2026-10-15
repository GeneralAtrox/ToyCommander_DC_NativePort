#include "game.h"

/* Writes one 32-byte strip vertex at the output pointer r14 and advances r14 past it.
   Layout: end-of-vertex word, x, y, inv_w, alpha, then red, green, blue. */
void Lib_VtxEmitColorAF(const LibClipPos *pos, const LibClipColor *color)
{
    f32 *vtx;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    f32 x;
    f32 y;
    f32 inv_w;

    vtx = (f32 *)(uintptr_t)sh4_r(14);

    /* Read every input before any store: the output may overlap the inputs. */
    red = color->rgb[0];
    sh4_set_fr(5, red);
    green = color->rgb[1];
    sh4_set_fr(6, green);
    blue = color->rgb[2];
    sh4_set_fr(7, blue);
    alpha = color->alpha;
    sh4_set_fr(4, alpha);

    x = pos->x;
    sh4_set_fr(1, x);
    y = pos->y;
    sh4_set_fr(2, y);
    inv_w = pos->inv_w;
    sh4_set_fr(3, inv_w);

    sh4_fschg();

    /* Pair stores, highest words first. */
    vtx[6] = green;
    vtx[7] = blue;

    vtx[4] = alpha;
    vtx[5] = red;

    vtx[2] = y;
    vtx[3] = inv_w;

    sh4_fschg();

    vtx[1] = x;
    *(u32 *)vtx = 0xe0000000u;

    sh4_set_r(14, sh4_r(14) + 0x20u);
}
