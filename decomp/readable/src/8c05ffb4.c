#include "game.h"

void Shape_FitCylinderBound(CylinderBody *cylinder)
{
    u32 n1, n2;
    Vec3 vec3;
    f32 x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15;

    x1 = cylinder->end_a.x;
    x2 = cylinder->end_b.x;
    x3 = cylinder->end_a.y;
    x4 = cylinder->end_b.y;
    vec3.z = cylinder->end_b.z - cylinder->end_a.z;
    vec3.y = x4 - x3;
    (&vec3)->x = x2 - x1;
    x5 = Vec3_LengthSq(&vec3);
    x6 = cylinder->radius_a;
    x7 = x6 * x6;
    x8 = cylinder->radius_b;
    x9 = ((x8 * x8 - x7) / x5 + 1.0f) * 0.5f;
    if (!(x9 > 0.0f)) {
        n1 = *(u32 *)&cylinder->end_a.y;
        *(u32 *)cylinder = *(u32 *)&cylinder->end_a;
        *(u32 *)&cylinder->bound.center.y = n1;
        *(u32 *)&cylinder->bound.center.z = *(u32 *)&cylinder->end_a.z;
        cylinder->bound.radius = cylinder->radius_a;
    } else {
        if (!(1.0f > x9)) {
            n2 = *(u32 *)&cylinder->end_b.y;
            *(u32 *)cylinder = *(u32 *)&cylinder->end_b;
            *(u32 *)&cylinder->bound.center.y = n2;
            *(u32 *)&cylinder->bound.center.z = *(u32 *)&cylinder->end_b.z;
            x10 = cylinder->radius_b;
        } else {
            x11 = vec3.y;
            x12 = (&vec3)->x * x9;
            vec3.z = vec3.z * x9;
            vec3.y = x11 * x9;
            (&vec3)->x = x12;
            x13 = cylinder->end_a.y;
            x14 = vec3.y;
            x15 = cylinder->end_a.x + (&vec3)->x;
            cylinder->bound.center.z = cylinder->end_a.z + vec3.z;
            cylinder->bound.center.y = x13 + x14;
            cylinder->bound.center.x = x15;
            x10 = sh4_fsqrt_rm(sh4_fmac(x9, x5 * x9, x7));
        }
        cylinder->bound.radius = x10;
    }
}
