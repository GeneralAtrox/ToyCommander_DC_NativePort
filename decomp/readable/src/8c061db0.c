#include "game.h"

/* Absolute value. Only compared against a limit, so a denormal needs no special case. */
static f32 absf(f32 x)
{
    return x < 0.0f ? -x : x;
}

/* The SH-4 reads a denormal operand (FPSCR.DN=1) as a signed zero. */
static f32 flushDenormal(f32 x)
{
    union { u32 u; f32 f; } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0) {
        v.u &= 0x80000000u;
    }
    return v.f;
}

/* Builds an orthonormal basis from the bank direction in fr12..fr14 and writes it to the back bank:
 * column 0 is the normalised direction, column 1 is the cross product of the two perpendicular vectors,
 * column 2 is a unit vector perpendicular to the direction, column 3 is the identity. */
void Xmtrx_BasisFromBankDir(void)
{
    u32 r4 = (u32)(uintptr_t)&g_vecNormalizeEpsilon;
    f32 dirX = sh4_fr(12);
    f32 dirY = sh4_fr(13);
    f32 dirZ = sh4_fr(14);
    f32 dirW = sh4_fr(15);
    f32 dir[4];
    f32 dirLenSq;
    f32 invDirLen;
    f32 unit[3];
    f32 side[4];
    f32 sideLenSq;
    f32 invSideLen;
    f32 sideUnit[3];
    f32 cross[3];

    /* Copy the direction into the back bank, then bring it forward again. */
    sh4_fschg();
    sh4_set_xf(12, dirX);
    sh4_set_xf(13, dirY);
    sh4_set_xf(14, dirZ);
    sh4_set_xf(15, dirW);
    sh4_frchg();
    dirX = sh4_fr(12);
    dirY = sh4_fr(13);
    dirZ = sh4_fr(14);
    sh4_fschg();

    dir[0] = dirX;
    dir[1] = dirY;
    dir[2] = dirZ;
    dir[3] = 0.0f;
    dirLenSq = sh4_fipr(dir, dir);
    invDirLen = sh4_fsrra(dirLenSq);

    if (dirLenSq > g_vecNormalizeEpsilon) {
        r4 = (u32)(uintptr_t)&g_basisParallelLimit;
        unit[0] = dirX * invDirLen;
        unit[1] = dirY * invDirLen;
        unit[2] = dirZ * invDirLen;

        /* Cross the direction with the x axis, or with the y axis when it is nearly parallel to y. */
        if (absf(unit[1]) > g_basisParallelLimit) {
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
    sideUnit[2] = side[2] * flushDenormal(invSideLen);

    cross[0] = unit[2] * sideUnit[1] - unit[1] * sideUnit[2];
    cross[1] = unit[0] * flushDenormal(sideUnit[2]) - unit[2] * sideUnit[0];
    cross[2] = unit[1] * sideUnit[0] - unit[0] * flushDenormal(sideUnit[1]);

    /* Column-major 4x4: column 0 = unit, column 1 = cross, column 2 = sideUnit, column 3 = (0, 0, 0, 1). */
    sh4_set_r(4, r4);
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
