#include "tc_rt.h"

u32 fn_8c0677bc(s32 param_1, s32 param_2, u32 param_3, s32 param_4, u32 param_r5)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 base;
    u32 uVar4;
    u32 uVar5 = 0;
    u32 r0;
    s32 r4;
    s32 r7;

    /* mul.l #0x5c,r4 + literal 0x8c0ff0e4 */
    base = 0x8c0ff0e4u + (u32)param_1 * 0x5cu;
    wr32(base + 0x54, (u32)param_4);
    wr32(base + 0x50, param_3);
    r4 = (s32)rd32(0x8c0a7590u);
    /* delay slot of bt/s: r10 = [base] is loaded before the branch */
    uVar4 = rd32(base);
    if (r4 != 0) {
        wr32(0x8c0a8920u, (u32)r4);
        wr32(0x8c0a7590u, 0);
    }

    /* mov.b r6,@r15 / mov.b @r15,r7: sign-extended low byte of param_2 */
    r7 = (s32)(s8)(u8)param_2;
    args.r[0] = uVar4;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = (u32)r7;
    r0 = tc_call(0x8c0b0f58u, &args);
    if (r0 == 0) {
        if (param_4 == 0) {
            do {
                args.r[0] = uVar4;
                r0 = tc_call(0x8c0b1018u, &args);
            } while (r0 != 0);
            if (rd32(base + 0x14) == 0) {
                uVar5 = 1;
            }
        } else {
            uVar5 = 1;
        }
    }

    if (rd32(0x8c0a7590u) == 0 && rd32(0x8c0a8920u) != 0) {
        wr32(0x8c0a7590u, rd32(0x8c0a8920u));
        wr32(0x8c0a8920u, 0);
    }
    return uVar5;
}
