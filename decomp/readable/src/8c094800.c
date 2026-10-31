#include "game.h"

static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 ldexpf(f32 x, s32 exp)
{
    u32 n1;

    n1 = f2u(Lib_FloatScaleByPow2(exp, x));
    if ((n1 & 0x7f800000u) == 0x7f800000u) {
        if ((n1 & 0x007fffffu) != 0) {
            g_errno = 0x44d;
        } else {
            g_errno = 0x44c;
        }
    }
    return u2f(n1);
}
