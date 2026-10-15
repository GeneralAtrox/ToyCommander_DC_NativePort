#include "tc_rt.h"

u32 fn_8c0675e0(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, s32 param_8, u32 param_9, u32 param_10)
{
    TcArgs args = {0};
    /* Guest address of the original frame base (r15 after the prologue). Fixed, not input-dependent. */
    u32 frame = 0x8cffdfbcu;
    u32 ret1;
    u32 ret2;
    u32 r8;
    u32 p;
    u32 r9 = 0;
    u32 v;
    u32 i;

    v = rd32(0x8c0a7590u);
    if (v != 0) {
        wr32(0x8c0a8920u, v);
        wr32(0x8c0a7590u, 0);
    }

    /* Frame word that 0x8c067aa6 reaches through r7; the original reads it back after the call. */
    wr32(frame + 4, param_6);

    args.r[0] = param_3;
    args.r[1] = param_4;
    args.r[2] = param_5;
    args.r[3] = frame + 4;
    /* Stack arguments of 0x8c067aa6: pushed p10 then p9, so s0 = p9 and s1 = p10. */
    args.s[0] = param_9;
    args.s[1] = param_10;
    ret1 = tc_call(0x8c067aa6u, &args);

    if (ret1 != 0) {
        p = 0x8c0ff0e4u + (u32)param_1 * 0x5cu;
        wr32(p + 0x58, ret1);
        wr32(p + 0x54, (u32)param_8);
        wr32(p + 0x50, param_7);
        r8 = rd32(p);

        tc_call(0x8c0b427cu, &args);

        args.r[0] = frame + 0x14;
        tc_call(0x8c0b42a6u, &args);

        /* Copy the 8 bytes at frame+0x14 to frame+0x20 (the struct passed as s0 below). */
        for (i = 0; i < 8; i++) {
            wr8(frame + 0x20 + i, rd8(frame + 0x14 + i));
        }

        args.r[0] = r8;
        args.r[1] = param_2;
        args.r[2] = ret1;
        args.r[3] = rd32(frame + 4) >> 9;
        /* Stack arguments of 0x8c0b1194: pushed 0 (r10) then frame+0x20, so s0 = frame+0x20 and s1 = 0. */
        args.s[0] = frame + 0x20;
        args.s[1] = 0;
        ret2 = tc_call(0x8c0b1194u, &args);

        if (ret2 == 0) {
            if (param_8 == 0) {
                do {
                    args.r[0] = r8;
                    v = tc_call(0x8c0b1018u, &args);
                } while (v != 0);
                if (rd32(p + 0x14) == 0) {
                    r9 = 1;
                }
            } else {
                r9 = 1;
            }
        }
    }

    if (param_8 == 0 && rd32(0x8c0a7590u) == 0) {
        v = rd32(0x8c0a8920u);
        if (v != 0) {
            wr32(0x8c0a7590u, v);
            wr32(0x8c0a8920u, 0);
        }
    }
    return r9;
}
