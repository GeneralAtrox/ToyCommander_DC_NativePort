#include "tc_rt.h"

u32 fn_8c01cdaa(u32 param_1)
{
    TcArgs args = {0};
    u32 p1;
    u32 p2;
    u16 h1;
    u16 h2;
    s32 w1;
    s32 w2;
    u32 x1;
    u32 x2;
    u32 x7;
    u32 dst;
    f32 fv;

    /* First step: *param_1 goes to 8c01be64, its result is stored back, a halfword is read
       through it into the local at r15 (0x8cffdfe0), and *param_1 advances by 2. */
    args.r[0] = rd32(param_1);
    p1 = tc_call(0x8c01be64, &args);
    wr32(param_1, p1);
    h1 = rd16(p1);
    wr16(0x8cffdfe0, h1);
    wr32(param_1, p1 + 2);

    /* Second step: the same again. */
    args.r[0] = rd32(param_1);
    p2 = tc_call(0x8c01be64, &args);
    wr32(param_1, p2);
    h2 = rd16(p2);
    wr16(0x8cffdfe0, h2);
    wr32(param_1, p2 + 2);

    w1 = (s16)h1;
    w2 = (s16)h2;

    /* Dispatch on w2. r9 or r10 becomes dst: the callee's return value, or the entry value of
       r10 (w1 == 196) or r9 (otherwise) when no case matches. */
    if (w2 == 167 || w2 == 168) {
        args.r[0] = param_1;
        x1 = tc_call(0x8c01ca2c, &args);
        args.r[0] = param_1;
        x2 = tc_call(0x8c01ca2c, &args);
        args.r[0] = x1;
        args.r[1] = x2;
        if (w2 == 167) {
            dst = tc_call(0x8c0268ca, &args);
        } else {
            dst = tc_call(0x8c0268a8, &args);
        }
    } else if (w2 == 170) {
        args.r[0] = param_1;
        x1 = tc_call(0x8c01ca2c, &args);
        args.r[0] = x1;
        dst = tc_call(0x8c0268ec, &args);
    } else if (w1 == 196) {
        dst = sh4_r(10);
    } else {
        dst = sh4_r(9);
    }

    if (w1 == 196) {
        args.r[0] = param_1;
        x7 = tc_call(0x8c01ca2c, &args);
        wr32(dst, x7);
    } else {
        args.r[0] = param_1;
        fv = tc_callf(0x8c01c0e8, &args);
        wrf32(dst, fv);
    }

    return 0;
}
