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
/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c054adc(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    u32 sq_p = 0;
    sq_start(&sq, sh4_r(14));
    r4 = (u32)param_r4;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    fr7 = param_fr7;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c054adc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c054ade  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c054ae0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c054ae2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c054ae4  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c054ae6  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c054ae8  add #-72,r15 */
    r15 -= 72u;
    /* 8c054aea  mov r4,r11 */
    r11 = r4;
    /* 8c054aec  mov r15,r4 */
    /* 8c054aee  add #8,r4 */
    r4 = r15 + 8u;
    /* 8c054af0  mov.l @(0x8c054c3c),r5 */
    /* 8c054af2  mov #4,r0 */
    r0 = 0x4u;
    /* 8c054af4  mov r4,r12 */
    r12 = r4;
    /* 8c054af6  fmov.s fr4,@(r0,r12) */
    sq_wrf32(&sq, r0 + r12, fr4);
    /* 8c054af8  mov #8,r0 */
    r0 = 0x8u;
    /* 8c054afa  fmov.s fr5,@(r0,r12) */
    sq_wrf32(&sq, r0 + r12, fr5);
    /* 8c054afc  mov #12,r0 */
    r0 = 0xcu;
    /* 8c054afe  fmov.s @r5,fr3 */
    fr3 = rdf32(0x8c0a77a0u);
    /* 8c054b00  mov r12,r13 */
    /* 8c054b02  mov r12,r3 */
    /* 8c054b04  add #16,r13 */
    r13 = r12 + 16u;
    /* 8c054b06  fmov.s fr3,@(r0,r12) */
    sq_wrf32(&sq, r0 + r12, fr3);
    /* 8c054b08  mov #4,r0 */
    r0 = 0x4u;
    /* 8c054b0a  add #32,r3 */
    r3 = r12 + 32u;
    /* 8c054b0c  fmov.s fr6,@(r0,r13) */
    sq_wrf32(&sq, r0 + r13, fr6);
    /* 8c054b0e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c054b10  fmov.s fr7,@(r0,r13) */
    sq_wrf32(&sq, r0 + r13, fr7);
    /* 8c054b12  mov #12,r0 */
    r0 = 0xcu;
    /* 8c054b14  fmov.s @r5,fr3 */
    fr3 = rdf32(0x8c0a77a0u);
    /* 8c054b16  fmov.s fr3,@(r0,r13) */
    sq_wrf32(&sq, r0 + r13, fr3);
    /* 8c054b18  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c054b1a  mov.l @r12,r2 */
    r2 = rd32(r4);
    /* 8c054b1c  mov.l @(4,r12),r1 */
    r1 = rd32(r4 + 4u);
    /* 8c054b1e  mov.l r2,@r3 */
    sq_wr32(&sq, r3, r2);
    /* 8c054b20  mov.l r1,@(4,r3) */
    sq_wr32(&sq, r3 + 4u, r1);
    /* 8c054b22  mov.l @(8,r12),r2 */
    r2 = rd32(r4 + 8u);
    /* 8c054b24  mov.l @(12,r12),r1 */
    r1 = rd32(r4 + 12u);
    /* 8c054b26  mov.l r2,@(8,r3) */
    sq_wr32(&sq, r3 + 8u, r2);
    /* 8c054b28  mov.l r1,@(12,r3) */
    sq_wr32(&sq, r3 + 12u, r1);
    /* 8c054b2a  mov r12,r0 */
    /* 8c054b2c  nop */
    /* 8c054b2e  add #48,r0 */
    r0 = r12 + 48u;
    /* 8c054b30  fldi0 fr5 */
    fr5 = 0.0f;
    /* 8c054b32  mov.l r0,@(4,r15) */
    wr32(r15 + 4u, r0);
    /* 8c054b34  mov.l @r13,r3 */
    r3 = rd32(r13);
    /* 8c054b36  mov.l @(4,r13),r2 */
    r2 = rd32(r13 + 4u);
    /* 8c054b38  mov.l r3,@r0 */
    sq_wr32(&sq, r0, r3);
    /* 8c054b3a  mov.l r2,@(4,r0) */
    sq_wr32(&sq, r0 + 4u, r2);
    /* 8c054b3c  mov.l @(12,r13),r2 */
    r2 = rd32(r13 + 12u);
    /* 8c054b3e  mov.l @(8,r13),r3 */
    r3 = rd32(r13 + 8u);
    /* 8c054b40  mov.l r3,@(8,r0) */
    sq_wr32(&sq, r0 + 8u, r3);
    /* 8c054b42  mov.l r2,@(12,r0) */
    sq_wr32(&sq, r0 + 12u, r2);
    /* 8c054b44  mov #4,r0 */
    /* 8c054b46  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r13 + 0x4u);
    /* 8c054b48  fmov.s @(r0,r12),fr3 */
    fr3 = rdf32(r4 + 0x4u);
    /* 8c054b4a  mov #8,r0 */
    /* 8c054b4c  fmov.s @(r0,r12),fr6 */
    fr6 = rdf32(r4 + 0x8u);
    /* 8c054b4e  fsub fr3,fr4 */
    fr4 = fr4 - fr3;
    /* 8c054b50  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x8u);
    /* 8c054b52  mov.l @(0x8c054c40),r3 */
    r3 = 0x8c0a77f4u;
    /* 8c054b54  fsub fr3,fr6 */
    fr6 = fr6 - fr3;
    /* 8c054b56  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c054b58  fcmp/eq fr3,fr4 */
    t = fr4 == fr3;
    /* 8c054b5a  bf/s 0x8c054b68; 8c054b5c  fmov.s @r3,fr7 */
    fr7 = rdf32(r3);
    do {
        if (!t) {
            /* 8c054b68  fcmp/eq fr3,fr6 */
            /* 8c054b6a  bf 0x8c054b70 */
            if (fr6 != fr3) {
                /* 8c054b70  fmov fr4,fr3 */
                /* 8c054b72  fmul fr4,fr3 */
                /* 8c054b74  fmov fr6,fr0 */
                /* 8c054b76  fmac fr0,fr6,fr3 */
                fr3 = sh4_fmac(fr6, fr6, (fr4 * fr4));
                /* 8c054b78  fmov fr3,fr5 */
                /* 8c054b7a  fsrra fr5 */
                fr5 = sh4_fsrra(fr3);
                /* 8c054b7c  fmul fr5,fr7 */
                fr7 = fr7 * fr5;
                /* 8c054b7e  fmov fr6,fr5 */
                /* 8c054b80  fmul fr7,fr5 */
                fr5 = fr6 * fr7;
                /* 8c054b82  fmul fr7,fr4 */
                fr4 = fr4 * fr7;
            } else {
                /* 8c054b6c  bra 0x8c054b84; 8c054b6e  fmov fr7,fr4 */
                fr4 = fr7;
            }
        } else {
            /* 8c054b5e  fcmp/eq fr3,fr6 */
            /* 8c054b60  bt 0x8c054bfc */
            if (fr6 == fr3) break;
            /* 8c054b62  fmov fr5,fr4 */
            fr4 = fr5;
            /* 8c054b64  bra 0x8c054b84; 8c054b66  fmov fr7,fr5 */
            fr5 = fr7;
        }
        /* 8c054b84  mov #4,r0 */
        r0 = 0x4u;
        /* 8c054b86  fmov.s @(r0,r12),fr2 */
        /* 8c054b88  fsub fr5,fr2 */
        fr2 = f_dn(rdf32(r12 + 0x4u)) - fr5;
        /* 8c054b8a  fmov.s fr2,@(r0,r12) */
        sq_wrf32(&sq, r0 + r12, fr2);
        /* 8c054b8c  mov #8,r0 */
        r0 = 0x8u;
        /* 8c054b8e  fmov.s @(r0,r12),fr3 */
        /* 8c054b90  fsub fr4,fr3 */
        fr3 = f_dn(rdf32(r12 + 0x8u)) - fr4;
        /* 8c054b92  fmov.s fr3,@(r0,r12) */
        sq_wrf32(&sq, r0 + r12, fr3);
        /* 8c054b94  mov #4,r0 */
        r0 = 0x4u;
        /* 8c054b96  fmov.s @(r0,r13),fr2 */
        /* 8c054b98  fsub fr5,fr2 */
        fr2 = f_dn(rdf32(r13 + 0x4u)) - fr5;
        /* 8c054b9a  fmov.s fr2,@(r0,r13) */
        sq_wrf32(&sq, r0 + r13, fr2);
        /* 8c054b9c  mov #8,r0 */
        r0 = 0x8u;
        /* 8c054b9e  fmov.s @(r0,r13),fr3 */
        /* 8c054ba0  fsub fr4,fr3 */
        fr3 = f_dn(rdf32(r13 + 0x8u)) - fr4;
        /* 8c054ba2  fmov.s fr3,@(r0,r13) */
        sq_wrf32(&sq, r0 + r13, fr3);
        /* 8c054ba4  mov #4,r0 */
        r0 = 0x4u;
        /* 8c054ba6  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c054ba8  fmov.s @(r0,r3),fr3 */
        /* 8c054baa  fadd fr5,fr3 */
        fr3 = rdf32(r3 + 0x4u) + fr5;
        /* 8c054bac  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054bae  mov #8,r0 */
        r0 = 0x8u;
        /* 8c054bb0  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c054bb2  fmov.s @(r0,r3),fr3 */
        /* 8c054bb4  fadd fr4,fr3 */
        fr3 = rdf32(r3 + 0x8u) + fr4;
        /* 8c054bb6  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054bb8  mov #4,r0 */
        r0 = 0x4u;
        /* 8c054bba  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c054bbc  fmov.s @(r0,r3),fr3 */
        /* 8c054bbe  fadd fr5,fr3 */
        fr3 = rdf32(r3 + 0x4u) + fr5;
        /* 8c054bc0  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054bc2  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c054bc4  mov #8,r0 */
        r0 = 0x8u;
        /* 8c054bc6  mov r4,r9 */
        /* 8c054bc8  fmov.s @(r0,r3),fr3 */
        fr3 = rdf32(r3 + 0x8u);
        /* 8c054bca  mov r12,r13 */
        r13 = r12;
        /* 8c054bcc  add #64,r9 */
        r9 = r4 + 64u;
        /* 8c054bce  fadd fr4,fr3 */
        fr3 = fr3 + fr4;
        /* 8c054bd0  cmp/hs r9,r13 */
        t = r12 >= r9;
        /* 8c054bd2  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054bd4  bt 0x8c054bf2 */
        if (!t) {
            /* 8c054bd6  mov.l @(0x8c054c48),r12 */
            r12 = 0xe0000000u;
            /* 8c054bd8  mov.l @(0x8c054c44),r10 */
            r10 = 0x8c058360u;
            do {
                /* 8c054bda  mov r11,r5 */
                /* 8c054bdc  mov r12,r6 */
                /* 8c054bde  jsr @r10; 8c054be0  mov r13,r4 */
                r4 = r13;
                sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                sq_p = sh4_r(14);
                a.r[0] = r13;
                a.r[1] = r11;
                a.r[2] = r12;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                r0 = tc_call(r10, &a);
                sq_moved(&sq, sq_p, sh4_r(14));
                r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c054be2  mov r11,r5 */
                /* 8c054be4  mov r12,r6 */
                /* 8c054be6  add #16,r13 */
                r13 += 16u;
                /* 8c054be8  jsr @r10; 8c054bea  mov r13,r4 */
                r4 = r13;
                sh4_set_r(13, r13);
                sq_p = sh4_r(14);
                a.r[0] = r13;
                a.r[1] = r11;
                a.r[2] = r12;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                r0 = tc_call(r10, &a);
                sq_moved(&sq, sq_p, sh4_r(14));
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c054bec  add #16,r13 */
                r13 += 16u;
                /* 8c054bee  cmp/hs r9,r13 */
                /* 8c054bf0  bf 0x8c054bda */
            } while (r13 < r9);
        }
        /* 8c054bf2  mov.l @(0x8c054c4c),r3 */
        r3 = 0xf0000000u;
        /* 8c054bf4  mov r14,r4 */
        /* 8c054bf6  add #-32,r4 */
        r4 = r14 - 32u;
        /* 8c054bf8  mov.l r3,@r4 */
        sq_wr32(&sq, r4, r3);
        /* 8c054bfa  pref @r4 */
        sq_pref(&sq, r4);
    } while (0);
    /* 8c054bfc  add #72,r15 */
    r15 += 72u;
    /* 8c054bfe  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c054c00  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c054c02  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c054c04  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c054c06  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c054c08  rts; 8c054c0a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
