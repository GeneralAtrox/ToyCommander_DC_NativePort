#include "tc_rt.h"

/* The SH-4 store queues: a store in the window 0xe0000000..0xe3ffffff lands in RAM and fills its bytes of queue
 * (address bit 5); pref @a sends a's queue to a's RAM block: the bytes stored since, the rest from the block the
 * queue last held. */
typedef struct { u32 from[2]; u32 marked[2]; u8 bytes[2][32]; u32 src[2][32]; } SqQueues;
static void sq_clr(u32 *s, u32 n) { while (n) s[--n] = 0; }
static u32 sq_in(u32 a) { return a - 0xe0000000u < 0x04000000u; }
static void sq_held(SqQueues *q, u32 b)
{
    if (sq_in(b)) { q->from[(b >> 5) & 1u] = 0x8c000000u | (b & 0x00ffffe0u); q->marked[(b >> 5) & 1u] = 0;
                    sq_clr(q->src[(b >> 5) & 1u], 32u); }
}
static void sq_start(SqQueues *q, u32 p)
{
    q->from[0] = 0; q->from[1] = 0; q->marked[0] = 0; q->marked[1] = 0; sq_clr(q->src[0], 64u);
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
            q->src[((a + i) >> 5) & 1u][(a + i) & 31u] = 0;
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
        b[j] = ((q->marked[k] >> j) & 1u) ? q->bytes[k][j] : q->src[k][j] ? (q->src[k][j] != to + j ? rd8(q->src[k][j]) : 0)
             : from != to ? rd8(from + j) : 0;
    for (j = 0; j < 32u; j++)
        if (((q->marked[k] >> j) & 1u) || (q->src[k][j] ? q->src[k][j] != to + j : from != to))
            wr8(to + j, b[j]);   /* a's own bytes stay as they are */
    q->from[k] = to;
    q->marked[k] = 0;
    sq_clr(q->src[k], 32u);
}
static void sq_moved(SqQueues *q, u32 p, u32 r)
{
    u32 b;
    if (!sq_in(p) || r <= p || r - p > 0x1000u) return;
    for (b = p & 0xffffffe0u; b < r; b += 0x20u) sq_held(q, b);
}
/* A mocked callee stored the bytes lo/hi mark (offsets 0..127) through a: those in the window are its own. */
static void sq_mark(SqQueues *q, u32 a, unsigned long long lo, unsigned long long hi)
{
    u32 j, b;
    for (j = 0; j < 128u; j++) {
        b = a + j;
        if (!(((j < 64u ? lo >> j : hi >> (j - 64u)) & 1u) && sq_in(b))) continue;
        q->marked[(b >> 5) & 1u] &= ~(1u << (b & 31u));
        q->src[(b >> 5) & 1u][b & 31u] = 0x8c000000u | (b & 0x00ffffffu);
    }
}
/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c071b88(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r6 = 0, r7 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    u32 sq_p = 0;
    sq_start(&sq, sh4_r(14));
    r4 = (u32)param_1;
    r6 = (u32)param_2;
    r7 = (u32)param_3;
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r6; (void)r7; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c071b88  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c071b8a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c071b8c  add #-8,r15 */
    r15 -= 8u;
    /* 8c071b8e  mova @(0x8c071cb0),r0 */
    /* 8c071b90  mov.l @(0x8c071cac),r2 */
    /* 8c071b92  mov.l @(0x8c071ca8),r3 */
    /* 8c071b94  mov r14,r13 */
    r13 = r14;
    /* 8c071b96  mov.l r7,@(4,r15) */
    wr32(r15 + 4u, r7);
    /* 8c071b98  fmov.s @r6,fr3 */
    fr3 = rdf32(r6);
    /* 8c071b9a  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c071b9c  fmov.s @r3,fr5 */
    fr5 = rdf32(0x8c0fd600u);
    /* 8c071b9e  fsub fr3,fr4 */
    fr4 = fr4 - fr3;
    /* 8c071ba0  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c071cb0u);
    /* 8c071ba2  fmov.s @r2,fr6 */
    fr6 = rdf32(0x8c0fd5fcu);
    /* 8c071ba4  fmov fr4,fr2 */
    /* 8c071ba6  fabs fr2 */
    /* 8c071ba8  fcmp/gt fr3,fr2 */
    t = f_abs(fr4) > fr3;
    /* 8c071baa  bf/s 0x8c071bba; 8c071bac  mov r14,r7 */
    r7 = r14;
    if (t) {
        /* 8c071bae  fmov.s @r4,fr2 */
        fr2 = rdf32(r4);
        /* 8c071bb0  fmov fr4,fr1 */
        fr1 = fr4;
        /* 8c071bb2  fsub fr6,fr2 */
        /* 8c071bb4  fmov fr2,fr4 */
        fr4 = (fr2 - fr6);
        /* 8c071bb6  bra 0x8c071bbc; 8c071bb8  fdiv fr1,fr4 */
        fr4 = fr4 / fr1;
    } else {
        /* 8c071bba  fldi1 fr4 */
        fr4 = 1.0f;
    }
    /* 8c071bbc  mov #12,r0 */
    r0 = 0xcu;
    /* 8c071bbe  fmov.s fr6,@r7 */
    sq_wrf32(&sq, r7, fr6);
    /* 8c071bc0  fmov.s fr5,@(r0,r7) */
    sq_wrf32(&sq, r0 + r7, fr5);
    /* 8c071bc2  mov #4,r0 */
    /* 8c071bc4  fmov.s @(r0,r6),fr3 */
    fr3 = rdf32(r6 + 0x4u);
    /* 8c071bc6  fmov.s @r6,fr8 */
    fr8 = rdf32(r6);
    /* 8c071bc8  fmov.s @(r0,r4),fr6 */
    fr6 = rdf32(r4 + 0x4u);
    /* 8c071bca  mov #8,r0 */
    /* 8c071bcc  fmul fr8,fr3 */
    fr3 = fr3 * fr8;
    /* 8c071bce  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c071bd0  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x8u);
    /* 8c071bd2  mov.l @(0x8c071cb4),r3 */
    /* 8c071bd4  fmov fr3,fr7 */
    /* 8c071bd6  fsub fr6,fr7 */
    fr7 = fr3 - fr6;
    /* 8c071bd8  fmov.s @(r0,r6),fr3 */
    fr3 = rdf32(r6 + 0x8u);
    /* 8c071bda  mov #4,r0 */
    r0 = 0x4u;
    /* 8c071bdc  fmul fr8,fr3 */
    fr3 = fr3 * fr8;
    /* 8c071bde  fmac fr0,fr7,fr6 */
    fr6 = sh4_fmac(fr0, fr7, fr6);
    /* 8c071be0  fmov fr3,fr8 */
    /* 8c071be2  fsub fr2,fr8 */
    fr8 = fr3 - fr2;
    /* 8c071be4  fmov fr6,fr3 */
    /* 8c071be6  fmul fr5,fr3 */
    fr3 = fr6 * fr5;
    /* 8c071be8  fmov.s fr3,@(r0,r7) */
    sq_wrf32(&sq, r0 + r7, fr3);
    /* 8c071bea  mov #8,r0 */
    r0 = 0x8u;
    /* 8c071bec  fmov.s @(r0,r4),fr3 */
    /* 8c071bee  fmac fr0,fr8,fr3 */
    fr3 = sh4_fmac(fr0, fr8, rdf32(r4 + 0x8u));
    /* 8c071bf0  fmul fr5,fr3 */
    fr3 = fr3 * fr5;
    /* 8c071bf2  fmov.s fr3,@(r0,r7) */
    sq_wrf32(&sq, r0 + r7, fr3);
    /* 8c071bf4  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c071bf6  mov.l @(4,r15),r6 */
    r6 = rd32(r15 + 4u);
    /* 8c071bf8  jsr @r3; 8c071bfa  mov r13,r4 */
    r4 = r13;
    sh4_set_r(13, r13);
    sq_p = sh4_r(14);
    sq_mark(&sq, r4, 0xfff0fff000ff0000ull, 0x0000000000000000ull);
    a.r[0] = r13;
    a.r[1] = param_r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c074e84u, &a);
    sq_moved(&sq, sq_p, sh4_r(14));
    r14 = sh4_r(14);
    /* 8c071bfc  mov.l @(0x8c071cb8),r2 */
    r2 = 0xe0000000u;
    /* 8c071bfe  mov.l r2,@r14 */
    sq_wr32(&sq, r14, r2);
    /* 8c071c00  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c071c02  mov.l @(0x8c071cbc),r3 */
    /* 8c071c04  add #32,r14 */
    r14 += 32u;
    /* 8c071c06  mov r14,r4 */
    r4 = r14;
    /* 8c071c08  add #32,r14 */
    r14 += 32u;
    /* 8c071c0a  fmov.s @r3,fr3 */
    fr3 = rdf32(0x8c0fc3b0u);
    /* 8c071c0c  fmov.s fr3,@r4 */
    sq_wrf32(&sq, r4, fr3);
    /* 8c071c0e  pref @r4 */
    sq_pref(&sq, r4);
    /* 8c071c10  add #8,r15 */
    r15 += 8u;
    /* 8c071c12  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c071c14  rts; 8c071c16  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_r(14, r14);
    return;
}
