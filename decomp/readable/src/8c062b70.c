#include "game.h"

/* fabs: clear the sign bit, so -0.0 and NaN payloads match the SH-4 fabs exactly. */
static f32 abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* out = component-wise absolute value of m. Each element is read before it is written, so out may alias m. */
Mat3 *Mat3_Abs(Mat3 *out, const Mat3 *m)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        out->row[i].x = abs_f32(m->row[i].x);
        out->row[i].y = abs_f32(m->row[i].y);
        out->row[i].z = abs_f32(m->row[i].z);
    }
    return out;
}
