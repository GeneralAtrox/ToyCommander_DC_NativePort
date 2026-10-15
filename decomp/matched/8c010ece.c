#include "tc_rt.h"

void fn_8c010ece(void)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;

    /* 8c010ece: mov.l 0x8c010f94,r7 ; r7 = 0x8c0c78a0 (global) */
    r7 = 0x8c0c78a0u;
    /* 8c010ed0: mov #0x0,r4 */
    r4 = 0;
    /* 8c010ed2: mov.w 0x8c010f8c,r0 ; r0 = 0x114 */
    r0 = 0x114u;
    /* 8c010ed4..8c010ed6 */
    r3 = rd32(r7);
    wr32(r3 + r0, r4);
    /* 8c010ed8..8c010edc */
    r0 = r0 - 0xcu;
    r3 = rd32(r7);
    wr32(r3 + r0, r4);
    /* 8c010ede..8c010ee8 */
    r0 = r0 - 0x4u;
    r3 = rd32(r7);
    r2 = r3;
    r1 = rd32(r2 + r0);
    r0 = r0 + 0x8u;
    wr32(r3 + r0, r1);
    /* 8c010eea..8c010ef4 */
    r0 = r0 - 0x8u;
    r5 = rd32(r7);
    r6 = rd32(r7);
    r5 = rd32(r5 + r0);
    r0 = r0 + 0xcu;
    r6 = rd32(r6 + r0);
    /* 8c010ef6..8c010ef8: cmp/pl r6; bf 8c010f0c */
    if ((s32)r6 <= 0) {
        return;
    }
    /* LAB_8c010efa: loop body, the bt/s at 8c010f08 repeats it while r6 > 0 */
    do {
        /* 8c010efa..8c010f02 */
        r0 = 0xc0u;
        r6 = r6 - 1u;
        r3 = 0xa54u;
        wr32(r5 + r0, r4);
        /* 8c010f04..8c010f06 */
        r0 = 0xa50u;
        wr32(r5 + r0, r4);
        /* 8c010f08..8c010f0a: bt/s; delay slot add r3,r5 runs every iteration */
        r5 = r5 + r3;
    } while ((s32)r6 > 0);
    /* LAB_8c010f0c: rts */
}
