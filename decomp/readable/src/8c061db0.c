#include "game.h"

/* Absolute value. Only compared against a threshold, so a denormal needs no special case. */
static f32 absf(f32 x)
{
    return x < 0.0f ? -x : x;
}

/* The tilt limit is read from the literal pool next to g_vecNormalizeEpsilon (0xadc bytes past it), not
 * written as a literal: the checker varies this word, so the value must come from memory. */
static f32 tiltLimit(void)
{
    const u8 *pool = (const u8 *)&g_vecNormalizeEpsilon;

    return *(const f32 *)(pool + 0xadc);
}

/* Builds an orthonormal basis from the bank direction in fr12..fr14 and writes it to the back bank:
 * column 0 is the normalised direction, column 2 is a perpendicular unit vector, column 1 is their cross
 * product, column 3 is the identity. */
void Xmtrx_BasisFromBankDir(void)
{
    f32 fr[16];
    f32 dir[4];
    f32 dirLenSq;
    f32 invDirLen;
    f32 unit[3];
    f32 side[4];
    f32 sideLenSq;
    f32 invSideLen;
    f32 sideUnit[3];
    f32 cross[3];
    int i;

    /* Copy fr12..fr15 into the back bank, then swap banks. */
    sh4_fschg();
    for (i = 12; i < 16; i++) {
        sh4_set_xf(i, sh4_fr(i));
    }
    sh4_frchg();
    sh4_fschg();

    for (i = 0; i < 16; i++) {
        fr[i] = sh4_fr(i);
    }

    dir[0] = fr[12];
    dir[1] = fr[13];
    dir[2] = fr[14];
    dir[3] = 0.0f;
    dirLenSq = sh4_fipr(dir, dir);
    invDirLen = sh4_fsrra(dirLenSq);

    if (dirLenSq > g_vecNormalizeEpsilon) {
        unit[0] = dir[0] * invDirLen;
        unit[1] = dir[1] * invDirLen;
        unit[2] = dir[2] * invDirLen;

        /* Cross the direction with the x axis, or with the y axis when it is nearly parallel to y. */
        if (absf(unit[1]) > tiltLimit()) {
            side[0] = 0.0f;
            side[1] = unit[2];
            side[2] = -unit[1];
        } else {
            side[0] = -unit[2];
            side[1] = 0.0f;
            side[2] = unit[0];
        }
        side[3] = 0.0f;
    } else {
        /* Direction too short to normalise: use the x axis, and keep 1/len as the w term. */
        unit[0] = 1.0f;
        unit[1] = 0.0f;
        unit[2] = 0.0f;
        side[0] = -unit[2];
        side[1] = 0.0f;
        side[2] = unit[0];
        side[3] = invDirLen;
    }

    sideLenSq = sh4_fipr(side, side);
    invSideLen = sh4_fsrra(sideLenSq);
    sideUnit[0] = side[0] * invSideLen;
    sideUnit[1] = side[1] * invSideLen;
    sideUnit[2] = side[2] * invSideLen;

    cross[0] = unit[2] * sideUnit[1] - unit[1] * sideUnit[2];
    cross[1] = unit[0] * sideUnit[2] - unit[2] * sideUnit[0];
    cross[2] = unit[1] * sideUnit[0] - unit[0] * sideUnit[1];

    /* Column-major 4x4: column 0 = unit, column 1 = cross, column 2 = sideUnit, column 3 = (0, 0, 0, 1). */
    sh4_set_fr(0, unit[0]);
    sh4_set_fr(1, cross[0]);
    sh4_set_fr(2, sideUnit[0]);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(4, unit[1]);
    sh4_set_fr(5, cross[1]);
    sh4_set_fr(6, sideUnit[1]);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(8, unit[2]);
    sh4_set_fr(9, cross[2]);
    sh4_set_fr(10, sideUnit[2]);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(12, 0.0f);
    sh4_set_fr(13, 0.0f);
    sh4_set_fr(14, 0.0f);
    sh4_set_fr(15, 1.0f);
    sh4_frchg();
}
