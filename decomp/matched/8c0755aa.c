#include "tc_rt.h"

void fn_8c0755aa(void)
{
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r12;
    u32 r13;
    u32 r14;

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));

    r12 = 0x8c0ad690u;
    r13 = 0x8c1128a8u;
    r1 = r12 + 7u;
    r14 = sh4_r(14);
    r3 = rd32(r13);
    r4 = r12;
    r2 = 0x8c0fce10u;
    wr32(r3, r14);
    r14 = rd32(r2);
    r3 = 8u;
    wr32(r13, r2);

    wr8(r12, (u8)(rd8(r12) & 0xbfu));
    wr8(r1, (u8)(rd8(r1) & 0x1fu));
    r5 = rd32(r4);
    r4 += 4u;
    r6 = r14;
    wr32(r6, r5);
    r6 += 4u;
    r1 = rd32(r4);
    r4 += 4u;
    /* tst r3,r5 : T = ((r5 & r3) == 0) */
    wr32(r6, r1);
    r7 = rd32(r4);
    r4 += 4u;
    r6 += 4u; /* delay slot of bt/s, always executed */
    if ((r5 & r3) != 0u) {
        r4 = rd32(r4);
        r1 = 0xffffffc0u;
        r7 &= r1;
        r2 = rd32(r4);
        r4 += 4u;
        r7 |= r2;
        wr32(r6, r7);
        r6 += 4u;
        r7 = rd32(r4);
    }
    wr32(r6, r7);

    /* pref @r14 skipped */
    r4 = 0x8c0fce14u;
    r3 = rd32(r4);
    r14 += 0x20u; /* delay slot of bt/s, always executed */
    if (r3 != 0u) {
        r3 = rd32(r13);
        r5 = r12;
        r2 = 0x8c0fce14u;
        wr32(r3, r14);
        r3 = 8u;
        r14 = rd32(r4);
        wr32(r13, r2);
        r4 = r14;
        wr8(r12 + 3u, (u8)(rd8(r12 + 3u) | 0x2u));
        r6 = rd32(r5);
        r5 += 4u;
        wr32(r4, r6);
        r4 += 4u;
        r2 = rd32(r5);
        r5 += 4u;
        wr32(r4, r2);
        r7 = rd32(r5);
        r5 += 4u;
        r4 += 4u; /* delay slot of bt/s, always executed */
        if ((r6 & r3) != 0u) {
            r5 = rd32(r5);
            r2 = 0xffffffc0u;
            r7 &= r2;
            r2 = rd32(r5);
            r5 += 4u;
            r7 |= r2;
            wr32(r4, r7);
            r4 += 4u;
            r7 = rd32(r5);
        }
        wr32(r4, r7);
        /* pref @r14 skipped */
        r3 = 0x8c1128acu;
        r14 += 0x20u;
        wr32(r3, r14);
    }

    sh4_set_r(14, r14);
}
