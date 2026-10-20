#include "tc_rt.h"

/* fmov.s load. Each byte inside the pref'd block (key) comes from the store
 * queue copy eb (indexed by offset within the block); every other byte comes
 * from memory. */
static f32 sq_ldf(u32 x, u32 key, u32 sqon, const u8 *eb)
{
    union { u32 u; f32 f; } cv;
    u32 bits = 0u;
    u32 i = 0u;
    for (i = 0u; i < 4u; i++) {
        u32 y = x + i;
        u32 b = 0u;
        if (sqon != 0u && (y & 0x00ffffe0u) == key) {
            b = (u32)eb[y & 31u];
        } else {
            b = (u32)rd8(y);
        }
        bits = bits | (b << (8u * i));
    }
    cv.u = bits;
    return cv.f;
}

/* fmov.s store: bytes inside the pref'd block update the queue copy. */
static void sq_upd(u32 x, f32 v, u32 key, u32 sqon, u8 *eb)
{
    union { u32 u; f32 f; } cv;
    u32 i = 0u;
    cv.f = v;
    for (i = 0u; i < 4u; i++) {
        u32 y = x + i;
        if (sqon != 0u && (y & 0x00ffffe0u) == key) {
            eb[y & 31u] = (u8)(cv.u >> (8u * i));
        }
    }
}

void fn_8c09ce6c(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    s32 sv = 0;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r11 = 0u, r12 = 0u, r13 = 0u, r14 = 0u;
    u32 t = 0u;
    u32 k = 0u;
    u32 a = 0u;
    u32 key = 0u;
    u32 sqon = 0u;
    u8 eb[32] = {0};            /* store-queue copy of the pref'd block, by offset */
    f32 f1 = 0.0f, f3 = 0.0f;

    r4 = (u32)param_1;
    r6 = (u32)param_2;
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    /* block 1 */
    r7 = rd32(r4 + 4u);
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    r5 = r0 & 0xffu;
    sv = (s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = (u32)sv & 1u;           /* shar r0: T = low bit */
    r0 = 0u;                    /* delay slot mov #0,r0 */
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

    /* loop head: LAB_8c09ce82 */
    for (;;) {
        r1 = r0 & 0xffu;
        sv = (s32)(s16)rd16(r7 + 8u);
        r7 = r7 + 8u;
        r5 = r5 + r1;
        t = (u32)sv & 1u;       /* shar r0: T = low bit */
        r0 = (u32)(sv >> 1);
        r2 = rd32(r3 + r0);     /* delay slot */
        if (t != 0u) {
            break;              /* bt/s LAB_8c09ce96 */
        }
        t = (r2 == r6) ? 1u : 0u;   /* cmp/eq r2,r6 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);   /* delay slot */
        if (t == 0u) {
            break;              /* fall through to LAB_8c09ce96 */
        }
    }

    /* LAB_8c09ce96 */
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    r5 = r5 >> 1;               /* shlr r5 */

    /* pref @r14: sends the slot at r14, which was never stored to before this
     * point. The store queue then holds the block sent 0x40 bytes earlier, so
     * copy a-0x40 into the slot. */
    if (r14 >= 0xe0000000u && r14 < 0xe4000000u) {
        a = r14 & 0xffffffe0u;
        key = a & 0x00ffffe0u;
        sqon = 1u;
        for (k = 0u; k < 8u; k++) {
            u32 w = rd32(a - 0x40u + 4u * k);
            wr32(a + 4u * k, w);
            eb[4u * k + 0u] = (u8)(w & 0xffu);
            eb[4u * k + 1u] = (u8)((w >> 8) & 0xffu);
            eb[4u * k + 2u] = (u8)((w >> 16) & 0xffu);
            eb[4u * k + 3u] = (u8)((w >> 24) & 0xffu);
        }
    }
    r14 = r14 - 8u;

    /* LAB_8c09cea0 copy loop */
    do {
        /* fmov.s @r13+,fr1 */
        f1 = sq_ldf(r13, key, sqon, eb);
        r13 = r13 + 4u;
        r14 = r14 + 8u;
        /* fmov.s @r13+,fr3 */
        f3 = sq_ldf(r13, key, sqon, eb);
        r13 = r13 + 4u;
        r1 = 0u;
        r5 = r5 - 1u;
        t = (r5 == 0u) ? 1u : 0u;   /* dt r5 */
        /* fmov.s fr1,@r14 */
        wrf32(r14, f1);
        sq_upd(r14, f1, key, sqon, eb);
        r14 = r14 + 8u;
        /* fmov.s fr3,@r14 (delay slot) */
        wrf32(r14, f3);
        sq_upd(r14, f3, key, sqon, eb);
    } while (t == 0u);

    /* LAB_8c09ceb2 */
    r6 = rd32(r4 + 0x10u);
    r12 = r1;
    r14 = r14 + 8u;
    r11 = r1;

    /* jmp @r6: tail call */
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (k = 0u; k < 8u; k++) {
        args.fr[k] = 0.0f;
    }
    for (k = 0u; k < 8u; k++) {
        args.s[k] = rd32(0x8cffe000u + 4u * k);
    }
    (void)tc_call(r6, &args);
    return;
}
