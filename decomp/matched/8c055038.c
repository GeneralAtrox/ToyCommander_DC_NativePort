#include "tc_rt.h"

u32 fn_8c055038(u32 param_1)
{
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    s32 fpul;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    r3 = 0xff;
    r5 = rd32(param_1);
    fr0 = rdf32(param_1);
    fpul = (s32)r3;
    r0 = 0;
    fr1 = rdf32(param_1 + 4);
    fr3 = (f32)fpul;
    r6 = rd32(param_1 + 4);
    r7 = rd32(param_1 + 8);
    fr2 = rdf32(param_1 + 8);

    /* red: fmul in the delay slot of bt/s, always executed */
    fr0 = fr0 * fr3;
    if ((s32)r5 >= 0) {
        r1 = r3;
        fpul = sh4_ftrc(fr0);
        if ((s32)0x3f800000 > (s32)r5) {
            r1 = (u32)fpul;
        }
        r0 = r0 | r1;
    }
    r0 = r0 << 8;

    /* green */
    fr1 = fr1 * fr3;
    if ((s32)r6 >= 0) {
        r1 = r3;
        fpul = sh4_ftrc(fr1);
        if ((s32)0x3f800000 > (s32)r6) {
            r1 = (u32)fpul;
        }
        r0 = r0 | r1;
    }
    r0 = r0 << 8;

    /* blue */
    fr2 = fr2 * fr3;
    if ((s32)r7 >= 0) {
        fpul = sh4_ftrc(fr2);
        if ((s32)0x3f800000 > (s32)r7) {
            r3 = (u32)fpul;
        }
        r0 = r0 | r3;
    }

    return r0;
}
