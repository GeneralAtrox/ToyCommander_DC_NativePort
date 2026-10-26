#include "game.h"

void Spline_MeasureLength(Spline *s)
{
    u32 n1, n2;
    Vec3 vec3, vec32, vec33;
    f32 x1, x2, x3, x4, x5, x6, x7, x8;
    f32 *p;
    f32 *p2;
    f32 *p3;

    n1 = *(u32 *)&s->p0.y;
    *(u32 *)&vec3 = *(u32 *)&s->p0;
    *(u32 *)&vec3.y = n1;
    *(u32 *)&vec3.z = *(u32 *)&s->p0.z;
    s->length = 0.0f;
    x1 = 0.04f;
    for (;;) {
        if (!(1.02f > x1)) {
            break;
        }
        p = &s->c2.y;
        p2 = &s->c3.y;
        x2 = *p;
        x3 = *p2;
        x4 = sh4_fmac(x1, s->c3.x, s->c2.x);
        vec32.z = sh4_fmac(x1, p2[1], p[1]);
        vec32.y = sh4_fmac(x1, x3, x2);
        (&vec32)->x = x4;
        p3 = &s->c1.y;
        x5 = *p3;
        x6 = vec32.y;
        x7 = sh4_fmac(x1, (&vec32)->x, s->c1.x);
        vec32.z = sh4_fmac(x1, vec32.z, p3[1]);
        vec32.y = sh4_fmac(x1, x6, x5);
        (&vec32)->x = x7;
        SplineVec_MulAdd(&vec32, &s->p0, &vec32, x1);
        SplineVec_Sub(&vec33, &vec32, &vec3);
        x8 = sh4_fsqrt_rm(Vec3_LengthSq(&vec33));
        s->length = s->length + x8;
        n2 = *(u32 *)&vec32.y;
        *(u32 *)&vec3 = *(u32 *)&vec32;
        *(u32 *)&vec3.y = n2;
        *(u32 *)&vec3.z = *(u32 *)&vec32.z;
        x1 += 0.04f;
    }
}
