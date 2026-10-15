#include "tc_rt.h"

/* bsr 0x8c06efc4 with r4 = a0, r5 = a1 */
static u32 call_efc4(u32 a0, u32 a1)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = a0;
    a.r[1] = a1;
    return tc_call(0x8c06efc4u, &a);
}

/* jsr @r3 (0x8c06ede8) with r4 = a0, r5 = a1 */
static u32 call_ede8(u32 a0, u32 a1)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = a0;
    a.r[1] = a1;
    return tc_call(0x8c06ede8u, &a);
}

u32 fn_8c06f02e(u32 param_1, u32 param_2)
{
    u32 r0;

    /* sts.l PR,@-r15 is not reproducible (PR is not visible here).
       add #-8,r15: r15 = 0x8cffdff4 */
    wr32(0x8cffdff8u, param_1); /* mov.l r4,@(4,r15) */
    wr32(0x8cffdff4u, param_2); /* mov.l r5,@r15 */

    /* stdin: call efc4(param_1, "stdin") */
    r0 = call_efc4(param_1, 0x8c0a26f8u);
    if (r0 == 0) {
        if ((param_2 & 1u) != 0) {
            wr8(0x8c110cb8u, (u8)param_2);
            return 0u;
        }
        return 0xffffffffu;
    }

    /* stdout: call efc4(param_1, "stdout") */
    r0 = call_efc4(param_1, 0x8c0a2700u);
    if (r0 == 0) {
        if ((param_2 & 2u) != 0) {
            wr8(0x8c110cb9u, (u8)param_2);
            return 1u;
        }
        return 0xffffffffu;
    }

    /* stderr: call efc4(param_1, "stderr") */
    r0 = call_efc4(param_1, 0x8c0a2708u);
    if (r0 == 0) {
        if ((param_2 & 2u) != 0) {
            wr8(0x8c110cbau, (u8)param_2);
            return 2u;
        }
        return 0xffffffffu;
    }

    /* fall-through: tail-style jsr to 0x8c06ede8(param_1, param_2), r0 is its result */
    return call_ede8(param_1, param_2);
}
