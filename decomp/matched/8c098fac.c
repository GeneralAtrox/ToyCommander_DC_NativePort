#include "tc_rt.h"

s32 fn_8c098fac(u32 param_1)
{
    TcArgs a = {0};
    u32 sp;
    u32 r4;
    u32 r14;
    u32 r5;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r0v;

    /* prologue: parameter saved at r15 (0x8cffe000 - 12) */
    sp = 0x8cffdff4u;
    wr32(sp, param_1);

    r4 = rd32(0x8c0b023cu);
    if (r4 == 0u) {
        goto L_8fea;
    }
    r1 = rd32(r4);
    if (r1 == 0u) {
        goto L_8fea;
    }

    /* LAB_8c098fc2 */
    r3 = rd32(r4 + 0x10u);
    r14 = r1;
    r5 = 0u;
    if ((s32)r3 > 0) {
        for (;;) {
            /* LAB_8c098fcc */
            if (rd32(r14 + 0x70u) == 0u) {
                break;
            }
            /* LAB_8c098fd4 */
            r2 = rd32(r4 + 0x10u);
            r5 = r5 + 1u;
            r14 = r14 + 2000u;
            if ((s32)r5 >= (s32)r2) {
                break;
            }
        }
    }

    /* LAB_8c098fe0 */
    r1 = rd32(r4 + 0x10u);
    if ((s32)r5 >= (s32)r1) {
        goto L_9028;
    }
    goto L_8ffa;

L_8fea:
    /* LAB_8c098fea: r = call 8c04c18c(1, 2000, 0) */
    a.r[0] = 1u;
    a.r[1] = 2000u;
    a.r[2] = 0u;
    r14 = tc_call(0x8c04c18cu, &a);
    if (r14 == 0u) {
        goto L_9038;
    }

L_8ffa:
    /* call 8c08ed9a(r14, 0, 2000) */
    a.r[0] = r14;
    a.r[1] = 0u;
    a.r[2] = 2000u;
    (void)tc_call(0x8c08ed9au, &a);

    /* call 8c097160(param_1 reloaded from the frame) */
    a.r[0] = rd32(sp);
    r0v = tc_call(0x8c097160u, &a);
    wr32(r14 + 0x6cu, r0v);
    if (r0v != 0u) {
        /* LAB_8c099032 */
        wr32(r14 + 0x70u, 2u);
        goto L_9038;
    }

    /* LAB_8c099014 */
    r4 = rd32(0x8c0b023cu);
    if (r4 != 0u) {
        if (rd32(r4) != 0u) {
            goto L_9028;
        }
    }
    /* LAB_8c099022: call 8c04c1be(r14) */
    a.r[0] = r14;
    (void)tc_call(0x8c04c1beu, &a);

L_9028:
    /* LAB_8c099028 */
    return 0;

L_9038:
    /* LAB_8c099038 */
    return (s32)r14;
}
