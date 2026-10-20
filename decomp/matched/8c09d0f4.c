#include "tc_rt.h"

/* sign-extend the low byte */
static u32 sx8(u32 v)
{
    v &= 0xffu;
    return (v & 0x80u) ? (v | 0xffffff00u) : v;
}

/* sign-extend the low halfword */
static u32 sx16(u32 v)
{
    v &= 0xffffu;
    return (v & 0x8000u) ? (v | 0xffff0000u) : v;
}

/* shar by 1: arithmetic shift right, the bit shifted out goes to T (caller tests it) */
static u32 sar1(u32 v)
{
    return (v >> 1) | (v & 0x80000000u);
}

void fn_8c09d0f4(u32 param_1, s32 param_2)
{
    u32 P = param_1;
    u32 r6 = (u32)param_2;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    /* r0 = r8 (entry value) at 8c09d124: the table base used for the rest of the function */
    u32 B = r8;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r5 = 0u;
    u32 r7 = 0u;
    u32 t = 0u;
    TcArgs args;
    u32 i;

    /* 8c09d0f4 */
    r7 = rd32(P + 4u);
    r5 = rd8(r7 + 2u);
    r0 = sx16(rd16(r7));
    r3 = rd32(P + 8u);
    t = r0 & 1u;
    r0 = sar1(r0);
    r0 = 0u; /* mov #0,r0 in the delay slot of bf/s */
    if (t != 0u) {
        /* 8c09d104 */
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

    /* 8c09d10a loop */
    for (;;) {
        r1 = r0 & 0xffu;
        r0 = sx16(rd16(r7 + 8u));
        r7 = r7 + 8u;
        r5 = r5 + r1;
        t = r0 & 1u;
        r0 = sar1(r0);
        r2 = rd32(r3 + r0);
        if (t != 0u) {
            break; /* bt/s 8c09d11e */
        }
        /* 8c09d118 */
        t = (r2 == r6) ? 1u : 0u;
        r0 = sx8(rd8(r7 + 2u)); /* delay slot of bt/s 8c09d10a */
        if (t == 0u) {
            break; /* fall through to 8c09d11e */
        }
    }

    /* 8c09d11e */
    wr32(P + 4u, r7);
    wr32(P + 0x10u, r2);
    r7 = 0x00ffffffu;
    r0 = r8; /* mov r8,r0 */

    /* 8c09d126 loop */
    for (;;) {
        r8 = sx8(rd8(r10));
        r10 = r10 + 1u;
        t = r8 & 1u;
        r8 = sar1(r8) - 0x80u; /* delay slot of bt/s 8c09d0e8 */
        if (t != 0u) {
            /* 8c09d0e8 */
            r10 = sx8(rd8(r9));
            r9 = r9 + 1u;
            r10 = r10 << 3;
            r3 = rd32(P);
            r10 = r3 + r10;
        }

        /* 8c09d12e */
        r2 = sx8(rd8(r10));
        r10 = r10 + 1u;
        r8 = r8 << 2;
        t = r2 & 1u;
        r2 = sar1(r2);
        r3 = rd32(B + r8);
        r2 = r2 - 0x80u;
        r12 = r12 + r3; /* delay slot of bf/s 8c09d146 */
        if (t != 0u) {
            /* 8c09d13c */
            r10 = sx8(rd8(r9));
            r9 = r9 + 1u;
            r3 = rd32(P);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d146 */
        r2 = r2 << 2;
        r3 = rd32(B + r2);
        r3 = r3 << 16;
        r8 = sx8(rd8(r10));
        r10 = r10 + 1u;
        r12 = r12 + r3;
        r6 = rd32(r13);
        t = r8 & 1u;
        r8 = sar1(r8);
        r6 = r6 & r7; /* delay slot of bf/s 8c09d162 */
        if (t != 0u) {
            /* 8c09d158 */
            r10 = sx8(rd8(r9));
            r9 = r9 + 1u;
            r3 = rd32(P);
            r10 = (r10 << 3) + r3;
        }

        /* 8c09d162 */
        r8 = r8 << 2;
        r5 = r5 - 1u;
        t = (r5 == 0u) ? 1u : 0u;
        r1 = ~r7;
        r3 = rd32(B + r8);
        r2 = r6;
        r11 = r11 + r3;
        r2 = r2 << 16;
        r2 = r2 & r1;
        r1 = r12;
        r6 = r6 + r2;
        r1 = r1 + r11;
        r1 = r1 + r6;
        wr32(r14, r1);
        wr32(r14 + 4u, r1);
        r14 = r14 + 8u;
        r13 = r13 + 8u; /* delay slot of bf/s 8c09d126 */
        if (t != 0u) {
            break; /* fall through to 8c09d184 */
        }
    }

    /* 8c09d184: tail jump through the pointer at r4+0x10 */
    r6 = rd32(P + 0x10u);
    r8 = B; /* mov r0,r8 in the delay slot of jmp */

    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = P;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
        args.rlo[i & 3u] = 0u;
    }
    (void)tc_call(r6, &args);
    return;
}
