#include "tc_rt.h"

/* The SH-4 store queues: a store in the window 0xe0000000..0xe3ffffff lands in RAM and fills its bytes of queue
 * (address bit 5); pref @a sends a's queue to a's RAM block: the bytes stored since, the rest from the block the
 * queue last held. */
typedef struct { u32 from[2]; u32 marked[2]; u8 bytes[2][32]; } SqQueues;
static u32 sq_in(u32 a) { return a - 0xe0000000u < 0x04000000u; }
static void sq_held(SqQueues *q, u32 b)
{
    if (sq_in(b)) { q->from[(b >> 5) & 1u] = 0x8c000000u | (b & 0x00ffffe0u); q->marked[(b >> 5) & 1u] = 0; }
}
static void sq_start(SqQueues *q, u32 p)
{
    q->from[0] = 0; q->from[1] = 0; q->marked[0] = 0; q->marked[1] = 0;
    p &= 0xffffffe0u;
    if (sq_in(p)) { sq_held(q, p - 0x40u); sq_held(q, p - 0x20u); }
}
static void sq_put(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    for (i = 0; i < n; i++)
        if (sq_in(a + i)) {
            q->marked[((a + i) >> 5) & 1u] |= 1u << ((a + i) & 31u);
            q->bytes[((a + i) >> 5) & 1u][(a + i) & 31u] = (u8)(v >> (8u * i));
        }
}
/* A store that also fills its bytes of queue. */
static void sq_wr8(SqQueues *q, u32 a, u8 v) { wr8(a, v); sq_put(q, a, 1u, v); }
static void sq_wr16(SqQueues *q, u32 a, u16 v) { wr16(a, v); sq_put(q, a, 2u, v); }
static void sq_wr32(SqQueues *q, u32 a, u32 v) { wr32(a, v); sq_put(q, a, 4u, v); }
static void sq_wrf32(SqQueues *q, u32 a, f32 v) { union { u32 u; f32 f; } b; b.f = v; wrf32(a, v); sq_put(q, a, 4u, b.u); }
static void sq_pref(SqQueues *q, u32 a)
{
    u8 b[32];
    u32 k, to, from, j;
    if (!sq_in(a)) return;
    k = (a >> 5) & 1u;
    to = 0x8c000000u | (a & 0x00ffffe0u);
    from = q->from[k] ? q->from[k] : to;
    for (j = 0; j < 32u; j++)
        b[j] = ((q->marked[k] >> j) & 1u) ? q->bytes[k][j] : from != to ? rd8(from + j) : 0;
    for (j = 0; j < 32u; j++)
        if (((q->marked[k] >> j) & 1u) || from != to) wr8(to + j, b[j]);   /* a's own bytes stay as they are */
    q->from[k] = to;
    q->marked[k] = 0;
}
static void sq_moved(SqQueues *q, u32 p, u32 r)
{
    u32 b;
    if (!sq_in(p) || r <= p || r - p > 0x1000u) return;
    for (b = p & 0xffffffe0u; b < r; b += 0x20u) sq_held(q, b);
}

void fn_8c07564c(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    u32 sq_p = 0;
    sq_start(&sq, sh4_r(14));
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c07564c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07564e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c075650  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c075652  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c075654  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c075656  add #-4,r15 */
    r15 -= 4u;
    /* 8c075658  mov r14,r5 */
    /* 8c07565a  mov.l @(0x8c075764),r10 */
    r10 = 0x8c04f090u;
    /* 8c07565c  add #-32,r5 */
    r5 = r14 - 32u;
    /* 8c07565e  mov #1,r6 */
    /* 8c075660  jsr @r10; 8c075662  mov r14,r4 */
    r4 = r14;
    sh4_set_r(10, r10);
    sq_p = sh4_r(14);
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = 0x1u;
    a.r[3] = 0;
    r0 = tc_call(0x8c04f090u, &a);
    sq_moved(&sq, sq_p, sh4_r(14));
    r10 = sh4_r(10); r14 = sh4_r(14);
    /* 8c075664  mov r14,r5 */
    /* 8c075666  mov r14,r4 */
    r4 = r14;
    /* 8c075668  add #-64,r5 */
    r5 = r14 - 64u;
    /* 8c07566a  mov #1,r6 */
    /* 8c07566c  jsr @r10; 8c07566e  add #-32,r4 */
    r4 -= 32u;
    sq_p = sh4_r(14);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0x1u;
    a.r[3] = 0;
    r0 = tc_call(r10, &a);
    sq_moved(&sq, sq_p, sh4_r(14));
    r10 = sh4_r(10); r14 = sh4_r(14);
    /* 8c075670  mov.l @(0x8c07575c),r11 */
    r11 = 0x8c0ad690u;
    /* 8c075672  add #-64,r14 */
    r14 -= 64u;
    /* 8c075674  mov r14,r6 */
    r6 = r14;
    /* 8c075676  mov.b @r11,r0 */
    r0 = (u32)(s32)(s8)rd8(0x8c0ad690u);
    /* 8c075678  mov r11,r3 */
    /* 8c07567a  add #7,r3 */
    r3 = 0x8c0ad697u;
    /* 8c07567c  mov r11,r4 */
    /* 8c07567e  or #0x40,r0 */
    r0 |= 0x40u;
    /* 8c075680  mov.b r0,@r11 */
    sq_wr8(&sq, r11, (u8)r0);
    /* 8c075682  mov.b @r3,r0 */
    /* 8c075684  and #0x1f,r0 */
    /* 8c075686  or #0x20,r0 */
    r0 = ((u32)(s32)(s8)rd8(0x8c0ad697u) & 0x1fu) | 0x20u;
    /* 8c075688  mov.b r0,@r3 */
    sq_wr8(&sq, r3, (u8)r0);
    /* 8c07568a  mov #8,r3 */
    /* 8c07568c  mov.l @r4+,r5 */
    r5 = rd32(0x8c0ad690u);
    r4 = 0x8c0ad694u;
    /* 8c07568e  mov.l r5,@r6 */
    sq_wr32(&sq, r6, r5);
    /* 8c075690  add #4,r6 */
    r6 = r14 + 4u;
    /* 8c075692  mov.l @r4+,r2 */
    r2 = rd32(r4);
    r4 += 4u;
    /* 8c075694  tst r3,r5 */
    t = (r5 & 0x8u) == 0;
    /* 8c075696  mov.l r2,@r6 */
    sq_wr32(&sq, r6, r2);
    /* 8c075698  mov.l @r4+,r7 */
    r7 = rd32(r4);
    r4 += 4u;
    /* 8c07569a  bt/s 0x8c0756ae; 8c07569c  add #4,r6 */
    r6 += 4u;
    if (!t) {
        /* 8c07569e  mov.l @r4,r4 */
        r4 = rd32(r4);
        /* 8c0756a0  mov #-64,r2 */
        /* 8c0756a2  and r2,r7 */
        r7 &= 0xffffffc0u;
        /* 8c0756a4  mov.l @r4+,r0 */
        r0 = rd32(r4);
        r4 += 4u;
        /* 8c0756a6  or r0,r7 */
        r7 |= r0;
        /* 8c0756a8  mov.l r7,@r6 */
        sq_wr32(&sq, r6, r7);
        /* 8c0756aa  add #4,r6 */
        r6 += 4u;
        /* 8c0756ac  mov.l @r4,r7 */
        r7 = rd32(r4);
    }
    /* 8c0756ae  mov.l r7,@r6 */
    sq_wr32(&sq, r6, r7);
    /* 8c0756b0  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c0756b2  mov.l @(0x8c075758),r2 */
    /* 8c0756b4  mov.l @r2,r3 */
    /* 8c0756b6  tst r3,r3 */
    t = rd32(0x8c0fce14u) == 0;
    /* 8c0756b8  bt/s 0x8c075734; 8c0756ba  add #96,r14 */
    r14 += 96u;
    if (!t) {
        /* 8c0756bc  mov.l @(0x8c075760),r12 */
        r12 = 0x8c1128acu;
        /* 8c0756be  mov r14,r13 */
        /* 8c0756c0  mov.l @r12,r3 */
        /* 8c0756c2  sub r3,r13 */
        r13 = r14 - rd32(0x8c1128acu);
        /* 8c0756c4  cmp/pz r13 */
        /* 8c0756c6  bt 0x8c0756ca */
        if ((s32)r13 < 0) {
            /* 8c0756c8  add #31,r13 */
            r13 += 31u;
        }
        /* 8c0756ca  mov.l @(0x8c075744),r4 */
        r4 = 0x8c1128a8u;
        /* 8c0756cc  mov #-5,r3 */
        /* 8c0756ce  shad r3,r13 */
        r13 = (0x80000000u) == 0 ? r13 << (0x1bu) : (0x1bu) == 0 ? (u32)((s32)r13 >> 31) : (u32)((s32)r13 >> (32u - (0x1bu)));
        /* 8c0756d0  mov.l @(0x8c075754),r3 */
        r3 = 0x8c0fce10u;
        /* 8c0756d2  mov.l @r4,r1 */
        r1 = rd32(0x8c1128a8u);
        /* 8c0756d4  add #-3,r13 */
        r13 -= 3u;
        /* 8c0756d6  mov r13,r6 */
        /* 8c0756d8  mov.l r14,@r1 */
        sq_wr32(&sq, r1, r14);
        /* 8c0756da  mov r3,r1 */
        /* 8c0756dc  mov.l @r3,r14 */
        r14 = rd32(0x8c0fce10u);
        /* 8c0756de  mov.l r3,@r4 */
        sq_wr32(&sq, r4, r3);
        /* 8c0756e0  mov.l @r12,r5 */
        r5 = rd32(r12);
        /* 8c0756e2  jsr @r10; 8c0756e4  mov r14,r4 */
        r4 = r14;
        sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
        sq_p = sh4_r(14);
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r13;
        a.r[3] = r7;
        r0 = tc_call(r10, &a);
        sq_moved(&sq, sq_p, sh4_r(14));
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c0756e6  shll2 r13 */
        r13 <<= 5;
        /* 8c0756e8  mov r11,r4 */
        /* 8c0756ea  shll2 r13 */
        /* 8c0756ec  shll r13 */
        /* 8c0756ee  add r13,r14 */
        r14 += r13;
        /* 8c0756f0  mov.l r13,@r15 */
        wr32(r15, r13);
        /* 8c0756f2  mov r14,r6 */
        r6 = r14;
        /* 8c0756f4  mov.b @(3,r11),r0 */
        /* 8c0756f6  mov #8,r3 */
        /* 8c0756f8  and #0xfd,r0 */
        r0 = (u32)(s32)(s8)rd8(r11 + 3u) & 0xfdu;
        /* 8c0756fa  mov.b r0,@(3,r11) */
        sq_wr8(&sq, r11 + 3u, (u8)r0);
        /* 8c0756fc  mov.l @r4+,r5 */
        r5 = rd32(r11);
        r4 = r11 + 4u;
        /* 8c0756fe  mov.l r5,@r6 */
        sq_wr32(&sq, r6, r5);
        /* 8c075700  add #4,r6 */
        r6 = r14 + 4u;
        /* 8c075702  mov.l @r4+,r2 */
        r2 = rd32(r4);
        r4 += 4u;
        /* 8c075704  tst r3,r5 */
        t = (r5 & 0x8u) == 0;
        /* 8c075706  mov.l r2,@r6 */
        sq_wr32(&sq, r6, r2);
        /* 8c075708  mov.l @r4+,r7 */
        r7 = rd32(r4);
        r4 += 4u;
        /* 8c07570a  bt/s 0x8c07571e; 8c07570c  add #4,r6 */
        r6 += 4u;
        if (!t) {
            /* 8c07570e  mov.l @r4,r4 */
            r4 = rd32(r4);
            /* 8c075710  mov #-64,r2 */
            /* 8c075712  and r2,r7 */
            r7 &= 0xffffffc0u;
            /* 8c075714  mov.l @r4+,r0 */
            r0 = rd32(r4);
            r4 += 4u;
            /* 8c075716  or r0,r7 */
            r7 |= r0;
            /* 8c075718  mov.l r7,@r6 */
            sq_wr32(&sq, r6, r7);
            /* 8c07571a  add #4,r6 */
            r6 += 4u;
            /* 8c07571c  mov.l @r4,r7 */
            r7 = rd32(r4);
        }
        /* 8c07571e  mov.l r7,@r6 */
        sq_wr32(&sq, r6, r7);
        /* 8c075720  pref @r14 */
        sq_pref(&sq, r14);
        /* 8c075722  mov.l @r12,r3 */
        r3 = rd32(r12);
        /* 8c075724  mov #2,r6 */
        /* 8c075726  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c075728  add #32,r14 */
        r14 += 32u;
        /* 8c07572a  add r3,r5 */
        r5 += r3;
        /* 8c07572c  add #32,r5 */
        r5 += 32u;
        /* 8c07572e  jsr @r10; 8c075730  mov r14,r4 */
        r4 = r14;
        sh4_set_r(13, r13); sh4_set_r(14, r14);
        sq_p = sh4_r(14);
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = 0x2u;
        a.r[3] = r7;
        r0 = tc_call(r10, &a);
        sq_moved(&sq, sq_p, sh4_r(14));
        r14 = sh4_r(14);
        /* 8c075732  add #64,r14 */
        r14 += 64u;
    }
    /* 8c075734  add #4,r15 */
    r15 += 4u;
    /* 8c075736  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c075738  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07573a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07573c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07573e  rts; 8c075740  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
    return;
}
