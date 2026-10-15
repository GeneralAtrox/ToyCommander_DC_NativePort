#include "tc_rt.h"

u32 fn_8c05959c(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 r13;

    /* mov.l r5,@r15: the local at frame offset 0 (E-12) holds param_1 */
    wr32(0x8cffdff4u, param_1);

    /* call 8c077ab2(param_r4, 0x70000008) */
    args.r[0] = param_r4;
    args.r[1] = 0x70000008u;
    r13 = tc_call(0x8c077ab2u, &args);
    if (r13 == 0) {
        return 0;
    }

    /* call 8c04cb68(param_1, r13 + 512) */
    args.r[0] = param_1;
    args.r[1] = r13 + 512u;
    if (tc_call(0x8c04cb68u, &args) == 0) {
        return 0;
    }

    /* call 8c067e88(param_1; r0 = r13, r1 = param_1) */
    args.r[0] = param_1;
    args.rlo[0] = r13;
    args.rlo[1] = param_1;
    (void)tc_call(0x8c067e88u, &args);

    /* call 8c04ca3c(r13); result goes to r1 */
    args.r[0] = r13;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    {
        u32 r1 = tc_call(0x8c04ca3cu, &args);

        /* call 8c067e88(r13; r0 = r13 + 0x300, r1 = previous result) */
        args.r[0] = r13;
        args.rlo[0] = r13 + 0x300u;
        args.rlo[1] = r1;
        (void)tc_call(0x8c067e88u, &args);
    }

    /* push 0 (E-16), then call 8c04cc28(r13, 0x8c0fcf0c, r13 + 1024, 0; s0 = 0) */
    wr32(0x8cffdff0u, 0u);
    args.r[0] = r13;
    args.r[1] = 0x8c0fcf0cu;
    args.r[2] = r13 + 1024u;
    args.r[3] = 0u;
    args.s[0] = 0u;
    (void)tc_call(0x8c04cc28u, &args);

    /* call 8c0592c0(r13) */
    args.r[0] = r13;
    (void)tc_call(0x8c0592c0u, &args);

    return 1;
}
