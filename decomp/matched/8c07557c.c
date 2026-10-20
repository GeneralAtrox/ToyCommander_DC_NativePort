#include "tc_rt.h"

/* pref @a sends the store-queue slot for block a. Words of that block the original did
 * not store in this call still hold the block sent 0x40 bytes earlier (same slot).
 * Copy words first..7 from a-0x40 to a. Only store-queue addresses are affected. */
static void sq_send_fill(u32 a, u32 first)
{
    u32 i;

    if ((a & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    for (i = first; i < 8u; i++) {
        wr32(a + i * 4u, rd32(a - 0x40u + i * 4u));
    }
}

void fn_8c07557c(u32 param_1)
{
    u32 r4;
    u32 r5;
    u32 r14;
    u32 r7;
    u32 r2;
    u32 r6;
    u32 r0;

    r4 = param_1;
    r14 = sh4_r(14);
    r5 = r14;
    r7 = rd32(r4);
    r4 += 4;
    wr32(r5, r7);
    r5 += 4;
    r2 = rd32(r4);
    r4 += 4;
    wr32(r5, r2);
    r6 = rd32(r4);
    r4 += 4;
    /* tst #8,r7: T = ((r7 & 8) == 0); bt/s taken when T set */
    if ((r7 & 8u) == 0u) {
        /* delay slot: add #4,r5 */
        r5 += 4;
        wr32(r5, r6);
        /* words 0..2 stored; word 3 (r14+12) was not stored */
        sq_send_fill(r14, 3u);
    } else {
        /* delay slot: add #4,r5 */
        r5 += 4;
        r4 = rd32(r4);
        r2 = 0xffffffc0u;
        r6 &= r2;
        r0 = rd32(r4);
        r4 += 4;
        r6 |= r0;
        wr32(r5, r6);
        r5 += 4;
        r6 = rd32(r4);
        wr32(r5, r6);
        /* words 0..3 stored; words 4..7 were not */
        sq_send_fill(r14, 4u);
    }
    /* pref @r14 (sends the block at r14, a no-op in C), then add #0x20,r14 in its delay slot */
    sh4_set_r(14, r14 + 0x20u);
}
