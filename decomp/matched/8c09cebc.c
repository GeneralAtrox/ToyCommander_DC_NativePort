#include "tc_rt.h"

/* Store-queue window bookkeeping: slots this function sent with pref, and which of
 * their bytes it has stored to since. A load from an unstored byte of such a slot
 * (through the window or through its main-RAM alias) returns what the queue still
 * holds: the block sent 0x40 bytes earlier. Slots are keyed by their RAM offset. */
typedef struct {
    u32 slot[4];
    u32 mask[4];
    u32 n;
} SqState;

static int in_sq(u32 a)
{
    return (a >= 0xe0000000u && a <= 0xe3ffffffu) ? 1 : 0;
}

static int in_alias(u32 a)
{
    if (in_sq(a)) {
        return 1;
    }
    return ((a & 0x1f000000u) == 0x0c000000u && a < 0xe0000000u) ? 1 : 0;
}

static u32 key_of(u32 a)
{
    return a & 0x00ffffffu;
}

static int sq_find(const SqState *st, u32 slot)
{
    u32 i;
    for (i = 0; i < st->n; i++) {
        if (st->slot[i] == slot) {
            return (int)i;
        }
    }
    return -1;
}

static void sq_pref(SqState *st, u32 a)
{
    u32 s;
    if (!in_sq(a)) {
        return;
    }
    s = key_of(a) & ~0x1fu;
    if (sq_find(st, s) >= 0) {
        return;
    }
    if (st->n < 4u) {
        st->slot[st->n] = s;
        st->mask[st->n] = 0;
        st->n++;
    }
}

static void sq_store(SqState *st, u32 a, u32 v)
{
    u32 i;
    wr32(a, v);
    if (!in_alias(a)) {
        return;
    }
    for (i = 0; i < 4u; i++) {
        u32 b = key_of(a + i);
        int k = sq_find(st, b & ~0x1fu);
        if (k >= 0) {
            st->mask[k] |= 1u << (b & 0x1fu);
        }
    }
}

static int sq_stale(const SqState *st, u32 b)
{
    int k;
    u32 kb;
    if (!in_alias(b)) {
        return 0;
    }
    kb = key_of(b);
    k = sq_find(st, kb & ~0x1fu);
    if (k < 0) {
        return 0;
    }
    return ((st->mask[k] >> (kb & 0x1fu)) & 1u) ? 0 : 1;
}

static u32 sq_load(const SqState *st, u32 a)
{
    u32 i;
    u32 nstale = 0;
    u32 x;
    for (i = 0; i < 4u; i++) {
        nstale += (u32)sq_stale(st, a + i);
    }
    if (nstale == 0u) {
        return rd32(a);
    }
    if (nstale == 4u) {
        return rd32(a - 0x40u);
    }
    x = 0;
    for (i = 0; i < 4u; i++) {
        u32 b = a + i;
        u32 src = sq_stale(st, b) ? b - 0x40u : b;
        x |= (u32)rd8(src) << (8u * i);
    }
    return x;
}

/* Tail jump (jmp @r6) to another function. The original does not touch the stack,
 * so the callee's stack words are the guest words at r15 (0x8cffe000). */
static void tail_jump(u32 target, u32 a4, u32 a5, u32 a7,
                      u32 r11v, u32 r12v, u32 r13v, u32 r14v)
{
    TcArgs args;
    u32 i;

    sh4_set_r(11, r11v);
    sh4_set_r(12, r12v);
    sh4_set_r(13, r13v);
    sh4_set_r(14, r14v);

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = target;
    args.r[3] = a7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    (void)tc_call(target, &args);
}

void fn_8c09cebc(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r6 = (u32)param_2;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r5 = 0;
    u32 r7 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 t = 0;
    u32 fr1 = 0;
    u32 fr3 = 0;
    SqState sq;

    sq.n = 0;

    r7 = rd32(r4 + 4u);
    r5 = rd8(r7 + 2u);
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }
    r0 = 0;

ced2:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 += 8u;
    r5 += r1;
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) {
        goto cee6;
    }
    /* cee0 */
    t = (r2 == r6) ? 1u : 0u;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) {
        goto ced2;
    }

cee6:
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    t = r5 & 1u;
    r5 = (u32)((s32)r5 >> 1);
    sq_pref(&sq, r14);
    r1 = 0;
    if (t == 0u) {
        goto ce9c;
    }
    /* cef2 */
    fr1 = sq_load(&sq, r13);
    r13 += 4u;
    sq_store(&sq, r14, fr1);
    r14 += 8u;
    if ((s32)r5 > 0) {
        goto ce9c;
    }
    /* cefc */
    r6 = rd32(r4 + 0x10u);
    r12 = r1;
    r11 = r1;
    tail_jump(r6, r4, r5, r7, r11, r12, r13, r14);
    return;

ce9c:
    sq_pref(&sq, r14);
    r14 -= 8u;
cea0:
    fr1 = sq_load(&sq, r13);
    r13 += 4u;
    r14 += 8u;
    fr3 = sq_load(&sq, r13);
    r13 += 4u;
    r1 = 0;
    r5 -= 1u;
    t = (r5 == 0u) ? 1u : 0u;
    sq_store(&sq, r14, fr1);
    r14 += 8u;
    sq_store(&sq, r14, fr3);
    if (t == 0u) {
        goto cea0;
    }
    /* ceb2 */
    r6 = rd32(r4 + 0x10u);
    r12 = r1;
    r14 += 8u;
    r11 = r1;
    tail_jump(r6, r4, r5, r7, r11, r12, r13, r14);
    return;
}
