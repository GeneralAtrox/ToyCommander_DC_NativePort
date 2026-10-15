#include "tc_rt.h"

u32 fn_8c011498(u32 param_1, s32 param_2, u32 param_3)
{
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    r6 = param_3;
    if ((s32)r6 >= 0) {
        r1 = (u32)param_2;
        r2 = rd32(r1 + 0x34);
        r7 = r6;
        r3 = rd32(r2 + 0x40);
        if (r7 >= r3) {
            r6 = 0;
        } else {
            r6 = r7 * 3u;
            r6 = r6 << 4;
            r2 = rd32(r1 + 0x44);
            r6 = r2 + r6;
        }
        if (r6 != 0) {
            r3 = rd32(r6 + 0x24);
            r5 = (u32)param_2 + 0x24;
            r1 = rd32(r6 + 0x28);
            r4 = param_1;
            wr32(r4, r3);
            wr32(r4 + 4, r1);
            r3 = rd32(r6 + 0x2c);
            r6 = r4;
            wr32(r4 + 8, r3);
            fr9 = rdf32(r5);
            r5 += 4;
            fr5 = rdf32(r4);
            r4 += 4;
            fr8 = rdf32(r5);
            r5 += 4;
            fr6 = rdf32(r4);
            r4 += 4;
            fr5 = fr5 + fr9;
            fr4 = rdf32(r5);
            fr7 = rdf32(r4);
            fr6 = fr6 + fr8;
            fr7 = fr7 + fr4;
            wrf32(r4, fr7);
            r4 -= 4;
            wrf32(r4, fr6);
            wrf32(r6, fr5);
            return 1;
        }
    }

    r4 = param_1;
    r5 = (u32)param_2;
    r2 = rd32(r5 + 0x24);
    r3 = rd32(r5 + 0x28);
    wr32(r4, r2);
    wr32(r4 + 4, r3);
    r2 = rd32(r5 + 0x2c);
    wr32(r4 + 8, r2);
    return 0;
}
