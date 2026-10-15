#include "tc_rt.h"

void fn_8c079768(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 c;
    u32 g;
    u32 r1;
    u32 r2;
    u32 r3;

    (void)param_5;
    if (param_1 != 0u) {
        c = rdf32(0x8c079870u);
        f4 = rdf32(param_1 + 0u);
        f7 = c;
        f5 = rdf32(param_1 + 4u);
        f6 = rdf32(param_1 + 8u);
        f4 = f4 + f7;
        f5 = f5 + f7;
        r3 = 0x1000u;
        f6 = f6 + f7;
        r2 = rd32(param_1 + 0x14u);
        f3 = f7;
        f7 = rdf32(param_1 + 0xcu);
        f7 = f7 + f3;
        if ((r2 & r3) == 0u) {
            f8 = rdf32(0x8c079874u);
            f6 = f6 - f8;
            f5 = f5 + f8;
            f4 = f4 + f8;
            f7 = f7 - f8;
        } else {
            r1 = rd32(param_1 + 0x14u);
            if ((r1 & 0x2000u) != 0u) {
                f3 = 1.0f;
                f6 = f6 - f3;
                f5 = f5 + f3;
                f4 = f4 + f3;
                f7 = f7 - f3;
            }
        }
    } else {
        g = 0x8c0fc430u;
        f5 = 0.0f;
        f7 = rdf32(g + 4u);
        f6 = rdf32(g + 0u);
        f4 = f5;
    }

    if (param_2 != 0u) {
        wrf32(param_2, f4);
    }
    if (param_3 != 0u) {
        wrf32(param_3, f5);
    }
    if (param_4 != 0u) {
        wrf32(param_4, f6);
    }
    r2 = rd32(0x8cffe000u);
    if (r2 != 0u) {
        r3 = rd32(0x8cffe000u);
        wrf32(r3, f7);
    }
}
