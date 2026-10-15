#include "game.h"

/* Fills out with 16 points on the unit circle in the XY plane, evenly spaced: each is m applied to
 * (cos, sin, 0) of the angle. The angle is an SH-4 fsca word: a full turn is 0x10000. */
void Mat3_RingPoints16(const Mat3 *m, Vec3 *out)
{
    Vec3 dir;
    f32 sin_v;
    f32 cos_v;
    u32 angle;
    s32 i;

    Xmtrx_LoadMat3(m);
    dir.z = 0.0f;
    for (i = 0; i < 16; i++) {
        angle = (u32)i * 4096u;
        sh4_fsca(angle, &sin_v, &cos_v);
        dir.x = cos_v;
        dir.y = sin_v;
        Xmtrx_TransformDir(&out[i], &dir);
    }
}
