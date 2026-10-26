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

void fn_8c054830(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r6 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    u32 sq_p = 0;
    sq_start(&sq, sh4_r(14));
    r4 = (u32)param_1;
    r6 = (u32)param_3;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r6; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c054830  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c054832  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c054834  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c054836  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c054838  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05483a  add #-72,r15 */
    r15 -= 72u;
    /* 8c05483c  mov r6,r11 */
    r11 = r6;
    /* 8c05483e  mov r15,r6 */
    /* 8c054840  mov.l @r4,r3 */
    r3 = rd32(r4);
    /* 8c054842  add #8,r6 */
    r6 = r15 + 8u;
    /* 8c054844  mov.l @(4,r4),r2 */
    r2 = rd32(r4 + 4u);
    /* 8c054846  mov r6,r13 */
    r13 = r6;
    /* 8c054848  mov.l r3,@r13 */
    sq_wr32(&sq, r13, r3);
    /* 8c05484a  mov r13,r12 */
    /* 8c05484c  mov.l r2,@(4,r13) */
    sq_wr32(&sq, r13 + 4u, r2);
    /* 8c05484e  add #16,r12 */
    r12 = r13 + 16u;
    /* 8c054850  mov.l @(8,r4),r3 */
    r3 = rd32(r4 + 8u);
    /* 8c054852  mov r13,r1 */
    /* 8c054854  mov.l @(12,r4),r2 */
    r2 = rd32(r4 + 12u);
    /* 8c054856  add #32,r1 */
    r1 = r13 + 32u;
    /* 8c054858  mov.l r3,@(8,r13) */
    sq_wr32(&sq, r13 + 8u, r3);
    /* 8c05485a  mov.l r2,@(12,r13) */
    sq_wr32(&sq, r13 + 12u, r2);
    /* 8c05485c  mov.l @r5,r3 */
    r3 = rd32(param_2);
    /* 8c05485e  mov.l @(4,r5),r2 */
    r2 = rd32(param_2 + 4u);
    /* 8c054860  mov.l r3,@r12 */
    sq_wr32(&sq, r12, r3);
    /* 8c054862  mov.l r2,@(4,r12) */
    sq_wr32(&sq, r12 + 4u, r2);
    /* 8c054864  mov.l @(8,r5),r3 */
    r3 = rd32(param_2 + 8u);
    /* 8c054866  mov.l @(12,r5),r2 */
    r2 = rd32(param_2 + 12u);
    /* 8c054868  mov.l r3,@(8,r12) */
    sq_wr32(&sq, r12 + 8u, r3);
    /* 8c05486a  mov.l r2,@(12,r12) */
    sq_wr32(&sq, r12 + 12u, r2);
    /* 8c05486c  mov.l r1,@r15 */
    wr32(r15, r1);
    /* 8c05486e  mov.l @r13,r3 */
    r3 = rd32(r6);
    /* 8c054870  mov.l @(4,r13),r2 */
    r2 = rd32(r6 + 4u);
    /* 8c054872  mov.l r3,@r1 */
    sq_wr32(&sq, r1, r3);
    /* 8c054874  mov.l r2,@(4,r1) */
    sq_wr32(&sq, r1 + 4u, r2);
    /* 8c054876  mov.l @(8,r13),r3 */
    r3 = rd32(r6 + 8u);
    /* 8c054878  mov.l @(12,r13),r2 */
    r2 = rd32(r6 + 12u);
    /* 8c05487a  mov.l r3,@(8,r1) */
    sq_wr32(&sq, r1 + 8u, r3);
    /* 8c05487c  mov.l r2,@(12,r1) */
    sq_wr32(&sq, r1 + 12u, r2);
    /* 8c05487e  mov r13,r0 */
    /* 8c054880  nop */
    /* 8c054882  add #48,r0 */
    r0 = r13 + 48u;
    /* 8c054884  fldi0 fr6 */
    fr6 = 0.0f;
    /* 8c054886  mov.l r0,@(4,r15) */
    wr32(r15 + 4u, r0);
    /* 8c054888  mov.l @r12,r3 */
    r3 = rd32(r12);
    /* 8c05488a  mov.l @(4,r12),r2 */
    r2 = rd32(r12 + 4u);
    /* 8c05488c  mov.l r3,@r0 */
    sq_wr32(&sq, r0, r3);
    /* 8c05488e  mov.l r2,@(4,r0) */
    sq_wr32(&sq, r0 + 4u, r2);
    /* 8c054890  mov.l @(12,r12),r2 */
    r2 = rd32(r12 + 12u);
    /* 8c054892  mov.l @(8,r12),r3 */
    r3 = rd32(r12 + 8u);
    /* 8c054894  mov.l r3,@(8,r0) */
    sq_wr32(&sq, r0 + 8u, r3);
    /* 8c054896  mov.l r2,@(12,r0) */
    sq_wr32(&sq, r0 + 12u, r2);
    /* 8c054898  mov #4,r0 */
    /* 8c05489a  fmov.s @(r0,r12),fr4 */
    fr4 = rdf32(r12 + 0x4u);
    /* 8c05489c  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r6 + 0x4u);
    /* 8c05489e  mov #8,r0 */
    /* 8c0548a0  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r6 + 0x8u);
    /* 8c0548a2  fsub fr3,fr4 */
    fr4 = fr4 - fr3;
    /* 8c0548a4  fmov.s @(r0,r12),fr3 */
    fr3 = rdf32(r12 + 0x8u);
    /* 8c0548a6  mov.l @(0x8c054ac0),r3 */
    r3 = 0x8c0a77f4u;
    /* 8c0548a8  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c0548aa  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c0548ac  fcmp/eq fr3,fr4 */
    t = fr4 == fr3;
    /* 8c0548ae  bf/s 0x8c0548ba; 8c0548b0  fmov.s @r3,fr7 */
    fr7 = rdf32(r3);
    do {
        if (!t) {
            /* 8c0548ba  fcmp/eq fr3,fr5 */
            /* 8c0548bc  bf 0x8c0548c4 */
            if (fr5 != fr3) {
                /* 8c0548c4  fmov fr4,fr3 */
                /* 8c0548c6  fmul fr4,fr3 */
                /* 8c0548c8  fmov fr5,fr0 */
                /* 8c0548ca  fmac fr0,fr5,fr3 */
                fr3 = sh4_fmac(fr5, fr5, (fr4 * fr4));
                /* 8c0548cc  fmov fr3,fr6 */
                /* 8c0548ce  fsrra fr6 */
                fr6 = sh4_fsrra(fr3);
                /* 8c0548d0  fmul fr6,fr7 */
                fr7 = fr7 * fr6;
                /* 8c0548d2  fmov fr4,fr6 */
                fr6 = fr4;
                /* 8c0548d4  fmov fr5,fr4 */
                /* 8c0548d6  fmul fr7,fr4 */
                fr4 = fr5 * fr7;
                /* 8c0548d8  fmul fr7,fr6 */
                fr6 = fr6 * fr7;
            } else {
                /* 8c0548be  fmov fr6,fr4 */
                fr4 = fr6;
                /* 8c0548c0  bra 0x8c0548da; 8c0548c2  fmov fr7,fr6 */
                fr6 = fr7;
            }
        } else {
            /* 8c0548b2  fcmp/eq fr3,fr5 */
            /* 8c0548b4  bt 0x8c05494a */
            if (fr5 == fr3) break;
            /* 8c0548b6  bra 0x8c0548da; 8c0548b8  fmov fr7,fr4 */
            fr4 = fr7;
        }
        /* 8c0548da  mov #4,r0 */
        r0 = 0x4u;
        /* 8c0548dc  fmov.s @(r0,r13),fr2 */
        /* 8c0548de  fsub fr4,fr2 */
        fr2 = f_dn(rdf32(r13 + 0x4u)) - fr4;
        /* 8c0548e0  fmov.s fr2,@(r0,r13) */
        sq_wrf32(&sq, r0 + r13, fr2);
        /* 8c0548e2  mov #8,r0 */
        r0 = 0x8u;
        /* 8c0548e4  fmov.s @(r0,r13),fr3 */
        /* 8c0548e6  fsub fr6,fr3 */
        fr3 = f_dn(rdf32(r13 + 0x8u)) - fr6;
        /* 8c0548e8  fmov.s fr3,@(r0,r13) */
        sq_wrf32(&sq, r0 + r13, fr3);
        /* 8c0548ea  mov #4,r0 */
        r0 = 0x4u;
        /* 8c0548ec  fmov.s @(r0,r12),fr2 */
        /* 8c0548ee  fsub fr4,fr2 */
        fr2 = f_dn(rdf32(r12 + 0x4u)) - fr4;
        /* 8c0548f0  fmov.s fr2,@(r0,r12) */
        sq_wrf32(&sq, r0 + r12, fr2);
        /* 8c0548f2  mov #8,r0 */
        r0 = 0x8u;
        /* 8c0548f4  fmov.s @(r0,r12),fr3 */
        /* 8c0548f6  fsub fr6,fr3 */
        fr3 = f_dn(rdf32(r12 + 0x8u)) - fr6;
        /* 8c0548f8  fmov.s fr3,@(r0,r12) */
        sq_wrf32(&sq, r0 + r12, fr3);
        /* 8c0548fa  mov #4,r0 */
        r0 = 0x4u;
        /* 8c0548fc  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c0548fe  fmov.s @(r0,r3),fr3 */
        /* 8c054900  fadd fr4,fr3 */
        fr3 = rdf32(r3 + 0x4u) + fr4;
        /* 8c054902  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054904  mov #8,r0 */
        r0 = 0x8u;
        /* 8c054906  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c054908  fmov.s @(r0,r3),fr3 */
        /* 8c05490a  fadd fr6,fr3 */
        fr3 = rdf32(r3 + 0x8u) + fr6;
        /* 8c05490c  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c05490e  mov #4,r0 */
        r0 = 0x4u;
        /* 8c054910  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c054912  fmov.s @(r0,r3),fr3 */
        /* 8c054914  fadd fr4,fr3 */
        fr3 = rdf32(r3 + 0x4u) + fr4;
        /* 8c054916  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054918  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c05491a  mov #8,r0 */
        r0 = 0x8u;
        /* 8c05491c  mov r6,r10 */
        /* 8c05491e  fmov.s @(r0,r3),fr3 */
        fr3 = rdf32(r3 + 0x8u);
        /* 8c054920  add #64,r10 */
        r10 = r6 + 64u;
        /* 8c054922  cmp/hs r10,r13 */
        t = r13 >= r10;
        /* 8c054924  fadd fr6,fr3 */
        fr3 = fr3 + fr6;
        /* 8c054926  fmov.s fr3,@(r0,r3) */
        sq_wrf32(&sq, r0 + r3, fr3);
        /* 8c054928  bt 0x8c054940 */
        if (!t) {
            /* 8c05492a  mov.l @(0x8c054ac4),r12 */
            r12 = 0x8c058382u;
            do {
                /* 8c05492c  mov r11,r5 */
                /* 8c05492e  jsr @r12; 8c054930  mov r13,r4 */
                r4 = r13;
                sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                sq_p = sh4_r(14);
                a.r[0] = r13;
                a.r[1] = r11;
                a.r[2] = r6;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                r0 = tc_call(r12, &a);
                sq_moved(&sq, sq_p, sh4_r(14));
                r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c054932  mov r11,r5 */
                /* 8c054934  add #16,r13 */
                r13 += 16u;
                /* 8c054936  jsr @r12; 8c054938  mov r13,r4 */
                r4 = r13;
                sh4_set_r(13, r13);
                sq_p = sh4_r(14);
                a.r[0] = r13;
                a.r[1] = r11;
                a.r[2] = r6;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                r0 = tc_call(r12, &a);
                sq_moved(&sq, sq_p, sh4_r(14));
                r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c05493a  add #16,r13 */
                r13 += 16u;
                /* 8c05493c  cmp/hs r10,r13 */
                /* 8c05493e  bf 0x8c05492c */
            } while (r13 < r10);
        }
        /* 8c054940  mov.l @(0x8c054ac8),r3 */
        r3 = 0xf0000000u;
        /* 8c054942  mov r14,r4 */
        /* 8c054944  add #-32,r4 */
        r4 = r14 - 32u;
        /* 8c054946  mov.l r3,@r4 */
        sq_wr32(&sq, r4, r3);
        /* 8c054948  pref @r4 */
        sq_pref(&sq, r4);
    } while (0);
    /* 8c05494a  add #72,r15 */
    r15 += 72u;
    /* 8c05494c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c05494e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c054950  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c054952  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c054954  rts; 8c054956  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
