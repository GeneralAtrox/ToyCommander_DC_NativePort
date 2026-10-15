#include "tc_rt.h"

u32 fn_8c065d24(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs args = {0};
    u32 r13;
    u32 r8;
    u32 r10;
    u32 r0;
    u32 r3;
    u32 target;
    u32 arg1;

    r13 = param_1;
    r8 = rd32(r13);
    r13 += 4;
    r10 = 0;
    if ((s32)r8 <= 0) {
        return 1;
    }
    do {
        r0 = rd32(r13);
        r13 += 4;
        if (r0 == 1 || r0 == 2 || r0 == 5) {
            /* type 2 calls param_4(elem, param_5); types 1 and 5 call param_2(elem, param_3) */
            if (r0 == 2) {
                target = param_4;
                arg1 = param_5;
            } else {
                target = param_2;
                arg1 = param_3;
            }
            args.r[0] = rd32(r13 + 0x70);
            args.r[1] = arg1;
            args.r[2] = param_3;
            args.r[3] = param_4;
            r0 = tc_call(target, &args);
            wr32(r13 + 0x70, r0);
            r3 = rd32(r13 + 0x70);
            if (r3 == 0) {
                if (param_6 != 0) {
                    args.r[0] = r10;
                    args.r[1] = r13;
                    args.r[2] = param_3;
                    args.r[3] = param_4;
                    tc_call(param_6, &args);
                }
                return 0;
            }
            r13 += 140;
        } else if (r0 == 4) {
            r13 += 140;
        }
        r10 += 1;
    } while ((s32)r10 < (s32)r8);
    return 1;
}
