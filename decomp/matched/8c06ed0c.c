#include "tc_rt.h"

u32 fn_8c06ed0c(s32 param_1, u32 param_2)
{
    TcArgs args;
    u32 r13;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;

    r13 = (u32)param_1;

    /* mov.l r5,@r15 (delay slot of bt/s): the local at 0x8cffdff0 always receives param_2 */
    wr32(0x8cffdff0u, param_2);

    if (r13 == 0) {
        return 0;
    }
    r2 = rd32(r13 + 0xc);
    if (r2 == 0) {
        return 0;
    }
    r3 = rd32(r13 + 8);
    if ((s32)r3 <= 0) {
        return 0;
    }

    /* [r13+8] -= 1 */
    r1 = rd32(r13 + 8) - 1u;
    wr32(r13 + 8, r1);

    /* r6 = [r13+4]; saved to local at 0x8cffdff4 */
    r6 = rd32(r13 + 4);
    r3 = r6;
    wr32(0x8cffdff4u, r6);

    r2 = rd32(r13 + 8);
    r1 = rd32(r13 + 0xc);
    r5 = r1 + r2 * r3;

    /* jsr 0x8c04efa8 with r4 = param_2 (from the saved local), r5, r6 */
    args.r[0] = param_2;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = 0;
    {
        u32 i;
        for (i = 0; i < 8; i++) {
            args.s[i] = 0;
            if (i < 4) {
                args.fr[i] = 0.0f;
            }
        }
        args.rlo[0] = 0;
        args.rlo[1] = 0;
        args.rlo[2] = 0;
        args.rlo[3] = 0;
    }
    (void)tc_call(0x8c04efa8u, &args);

    return 1;
}
