#include "tc_rt.h"

/* Builds the argument block for a call: r4..r7 set, FPU argument registers and
 * stack words zeroed (none of this callee's arguments use them). */
static TcArgs mk_args(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs t;
    u32 i;

    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    for (i = 0; i < 8; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        t.rlo[i] = 0;
    }
    return t;
}

s32 fn_8c06e9b0(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs t;
    u32 r0;
    u32 r13;

    /* mov.l r6,@r15 : local slot at r15 = 0x8cffe000 - 20 */
    wr32(0x8cffdfecu, param_3);

    /* bsr 0x8c06e958 (r4 = param_1, r5 = param_2) */
    t = mk_args(param_1, param_2, param_3, 0);
    r0 = tc_call(0x8c06e958u, &t);

    if (r0 != 0) {
        /* LAB_8c06e9cc */
        wr32(r0 + 0xc, rd32(r0 + 0xc) + 1);
        return (s32)rd32(r0 + 0x4);
    }

    /* LAB_8c06e9d6 */
    if (rd32(param_1 + 0x10) == 0) {
        return 0;
    }

    /* jsr 0x8c04f0cc with r4 = [param_1+4] + 0x10 */
    t = mk_args(rd32(param_1 + 0x4) + 0x10, param_2, param_3, 0);
    r13 = tc_call(0x8c04f0ccu, &t);
    if (r13 == 0) {
        return 0;
    }

    /* LAB_8c06e9ea */
    if (rd32(param_1 + 0xc) != 0) {
        /* LAB_8c06e9f0: jsr @[param_1+0xc] with r4 = r13 + 0x10, r5 = param_2 */
        t = mk_args(r13 + 0x10, param_2, param_3, 0);
        (void)tc_call(rd32(param_1 + 0xc), &t);
    }

    /* LAB_8c06e9fa: jsr @[param_1+0x10] with r4 = param_2, r5 = r13 + 8, r6 = param_3 */
    t = mk_args(param_2, r13 + 0x8, param_3, 0);
    r0 = tc_call(rd32(param_1 + 0x10), &t);
    wr32(r13 + 0x4, r0);
    if (r0 == 0) {
        /* bt/s 0x8c06ea22 : jsr 0x8c04f102 with r4 = r13 */
        t = mk_args(r13, 0, 0, 0);
        (void)tc_call(0x8c04f102u, &t);
        return 0;
    }

    /* LAB_8c06ea0e */
    wr32(r13 + 0xc, 1);
    wr32(r13, rd32(param_1));
    wr32(param_1, r13);
    return (s32)rd32(r13 + 0x4);
}
