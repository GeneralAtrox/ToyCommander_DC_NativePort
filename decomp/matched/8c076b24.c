#include "tc_rt.h"

f32 fn_8c076b24(u32 param_r4, s32 param_r5)
{
    u32 r13 = param_r4;
    s32 r12 = 0;
    s32 r11 = 0;
    s32 r10 = param_r5;
    u32 r4;
    f32 fr3;
    f32 fr2;
    f32 fr0;
    TcArgs args = {0};

    if (r10 > 0) {
        do {
            if (r13 != 0) {
                args.r[0] = rd32(r13);
                args.r[1] = (u32)param_r5;
                r4 = tc_call(0x8c068320u, &args);
                if ((s32)r4 > r12) {
                    r12 = (s32)r4;
                }
            }
            r11 = r11 + 1;
            r13 = r13 + 4u;
        } while (r11 < r10);
    }

    fr3 = (f32)r12;
    fr2 = rdf32(0x8c0fcdf8u);
    fr0 = fr3 * fr2;
    return fr0;
}
