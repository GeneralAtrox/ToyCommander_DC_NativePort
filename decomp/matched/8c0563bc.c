#include "tc_rt.h"

s32 fn_8c0563bc(s32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 r9;
    u32 r13;
    u32 r4;
    u32 p3;

    r9 = (u32)param_1;
    /* mov.l r6,@r15: param_3 is spilled to the frame slot at r15 - 28 */
    wr32(0x8cffdfe4u, (u32)param_3);

    if (param_3 == 2) {
        /* 0x8c056434 */
        if (param_2 != 0) {
            r4 = 0;
            if (r9 != 0 && rd32(0x8c0a7788u) == 2) {
                r4 = rd32(r9 + 0x1cu);
            }
            wr32(param_2, r4);
        }
        return param_1;
    }

    /* 0x8c0563dc */
    args.r[0] = 0x3cu;
    r13 = tc_call(0x8c04f0ccu, &args);
    if (r13 != 0) {
        args.r[0] = r13;
        args.r[1] = 0x3cu;
        tc_call(0x8c04eed8u, &args);
    }

    p3 = rd32(0x8cffdfe4u);
    if (r13 != 0 && rd32(0x8c0a7788u) == 2) {
        args.r[0] = r13;
        args.r[1] = r9;
        args.r[2] = p3;
        r4 = tc_call(0x8c0589ccu, &args);
    } else {
        r4 = 0;
    }

    if (r4 == 0) {
        /* 0x8c05642a */
        args.r[0] = r13;
        tc_call(0x8c04f102u, &args);
        return 0;
    }
    if (param_2 == 0) {
        return (s32)r13;
    }
    if (r13 == 0 || rd32(0x8c0a7788u) != 2) {
        r4 = 0;
    } else {
        r4 = rd32(r13 + 0x1cu);
    }
    wr32(param_2, r4);
    return (s32)r13;
}
