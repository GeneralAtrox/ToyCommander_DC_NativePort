#include "tc_rt.h"

/* Calls the scripted callee with r4 = a0 and r5 = a1 (the only argument registers the original sets). */
static u32 call_r2(u32 target, u32 a0, u32 a1)
{
    TcArgs a = {0};
    a.r[0] = a0;
    a.r[1] = a1;
    return tc_call(target, &a);
}

s32 fn_8c07c1b4(u32 param_1)
{
    /* r13 = param, r12 = result (starts at -2). Local frame slot at @r15 = 0x8cffe000 - 20. */
    u32 r13 = param_1;
    u32 r12 = 0xFFFFFFFEu;
    u32 r4;

    if (r13 == 0u) {
        goto L_ret;
    }
    if (rd32(r13) != 0u) {
        /* bsr 0x8c07c1b4 (self call), r4 = *p; the callee is this function, so it is re-entered directly */
        r12 = (u32)fn_8c07c1b4(rd32(r13));
    }
    if ((rd32(r13 + 0x5cu) & 0x400u) != 0u) {
        goto L_ret;
    }
    if (r12 != 0xFFFFFFFEu) {
        goto L268;
    }

    /* 8c07c1e4 */
    r12 = call_r2(0x8c07b738u, r13, 0u);
    wr32(0x8cffdfecu, r12);
    if (r13 == rd32(0x8c1128bcu)) {
        r12 = call_r2(0x8c076abeu, r13, r12);
    }
    if (r12 != 0xFFFFFFFEu) {
        wr32(0x8c1128c4u, r13);
        if ((s32)r12 >= 0) {
            r4 = call_r2(0x8c077098u, r13, r12);
            if (r4 != 0u) {
                if ((rd32(r4 + 0x14u) & 0x80000000u) != 0u) {
                    wr32(r13 + 0x10u, r12);
                }
            }
            wr32(0x8c0ad6a4u, r4);
            (void)call_r2(0x8c07b5cau, r13, r12);
        }
    }

    /* 8c07c232 */
    if ((rd32(r13 + 0x60u) & 1u) != 0u) {
        r12 = call_r2(0x8c059794u, r13, r12);
    }

    /* 8c07c244 */
    if (rd32(0x8cffdfecu) != 0xFFFFFFFEu) {
        goto L_ret;
    }
    if ((rd32(r13 + 0x5cu) & 0x8000u) == 0u) {
        goto L_ret;
    }
    if (rd32(r13 + 0x7cu) == 0u) {
        goto L_ret;
    }
    (void)call_r2(rd32(r13 + 0x7cu), r13, 0xFFFFFFFEu);
    goto L_ret;

L268:
    /* 8c07c268 */
    if ((rd32(r13 + 0x5cu) & 0x8000u) == 0u) {
        goto L_ret;
    }
    if (rd32(r13 + 0x7cu) == 0u) {
        goto L_ret;
    }
    (void)call_r2(rd32(r13 + 0x7cu), r13, 0xFFFFFFFEu);

L_ret:
    return (s32)r12;
}
