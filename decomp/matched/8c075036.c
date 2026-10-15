#include "tc_rt.h"

void fn_8c075036(u32 param_r4, u32 param_r5, u32 param_r6)
{
    /* r15 after the prologue (6 pushes of 4 bytes, then add #-0x24) */
    u32 r15 = 0x8cffe000u - 0x3cu;
    u32 r9 = 0x8c0fc398u;   /* literal: address of global */
    u32 r3, r10, r11, r12, r13, r4, r5, r6, r2, r0;
    u32 cst = 0x8c0fc3c8u;  /* literal: address of second global */
    u32 i;
    f32 fr0, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11;
    TcArgs args;
    int t;

    /* 8c075044..8c07505e */
    r3 = rd32(r9);
    r12 = param_r4;
    r10 = rd32(r9);
    r13 = r15 + 0x0cu;
    fr3 = rdf32(r3 + 0x30u);
    r11 = param_r4 + 0x0cu;
    r10 = rd32(r10);
    wrf32(r15, fr3);

    /* jsr 8c053fd8 with r4 = r15+12, r5 = param_r5, r6 = param_r6 */
    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(r15 + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    args.r[0] = r15 + 0x0cu;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    (void)tc_call(0x8c053fd8u, &args);

    /* 8c075064 .. */
    r5 = cst;
    r6 = r13;
    fr6 = rdf32(r6);
    r6 += 4u;
    r4 = r11;
    fr8 = rdf32(r5);
    r5 += 4u;
    r4 += 8u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r2 = 1u;
    fr9 = rdf32(r5);
    r5 += 4u;
    fr8 = fr8 + fr6;
    fr4 = rdf32(r6);
    t = ((r10 & r2) == 0u);
    fr5 = rdf32(r5);
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(r4, fr5);
    r4 -= 4u;
    wrf32(r4, fr9);
    /* bt/s: delay slot executes first */
    wrf32(r11, fr8);
    if (t) {
        /* LAB_8c0750bc */
        r4 = r12 + 8u;
        fr4 = 0.0f;
        wrf32(r12, fr4);
        wrf32(r4, fr4);
        r4 -= 4u;
        wrf32(r4, fr4);
    } else {
        /* LAB_8c07508a */
        r6 = rd32(r9);
        r4 = r12;
        r5 = cst;
        r4 += 8u;
        r6 += 4u;
        fr9 = rdf32(r5);
        r5 += 4u;
        fr7 = rdf32(r6);
        r6 += 4u;
        fr8 = rdf32(r5);
        r5 += 4u;
        fr6 = rdf32(r6);
        r6 += 4u;
        fr9 = fr9 * fr7;
        fr5 = rdf32(r5);
        fr4 = rdf32(r6);
        fr8 = fr8 * fr6;
        fr5 = fr5 * fr4;
        wrf32(r4, fr5);
        r4 -= 4u;
        wrf32(r4, fr8);
        /* bra: delay slot */
        wrf32(r12, fr9);
    }

    /* LAB_8c0750c8 */
    r2 = 2u;
    t = ((r10 & r2) == 0u);
    if (!t) {
        /* LAB_8c0750ce */
        r6 = rd32(r9);
        r4 = r13;
        r5 = r12;
        fr3 = rdf32(r4);
        r4 += 4u;
        r6 += 0x10u;
        fr8 = rdf32(r5);
        r5 += 4u;
        r0 = 8u;
        fr10 = rdf32(r5);
        r5 += 4u;
        fr9 = rdf32(r5);
        wrf32(r15 + r0, fr3);
        fr7 = rdf32(r6);
        r6 += 4u;
        fr11 = rdf32(r4);
        r4 += 4u;
        fr0 = fr7;
        fr8 = fr8 + fr0 * fr3;
        fr5 = rdf32(r6);
        r6 += 4u;
        fr6 = rdf32(r4);
        fr4 = rdf32(r6);
        fr0 = fr5;
        fr10 = fr10 + fr0 * fr11;
        fr0 = fr4;
        fr9 = fr9 + fr0 * fr6;
        wrf32(r5, fr9);
        r5 -= 4u;
        wrf32(r5, fr10);
        wrf32(r12, fr8);
    }

    /* LAB_8c0750fe */
    r4 = r12;
    fr3 = rdf32(r15);
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 = r12;
    fr7 = 1.0f;
    fr7 = fr7 - fr3;
    fr5 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    r2 = 4u;
    fr4 = rdf32(r4);
    r4 = r11;
    fr6 = fr6 * fr7;
    t = ((r2 & r10) == 0u);
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    r5 = r11;
    wrf32(r12, fr6);
    r5 += 8u;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr3 = rdf32(r15);
    fr5 = rdf32(r4);
    r4 += 4u;
    fr6 = fr6 * fr3;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr3;
    fr4 = fr4 * fr3;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    /* bt/s: delay slot executes first */
    wrf32(r11, fr6);
    if (!t) {
        /* LAB_8c07513c */
        r6 = rd32(r9);
        r5 = r15 + 0x18u;
        r4 = r12;
        r6 += 0x1cu;
        fr9 = rdf32(r5);
        r5 += 4u;
        fr10 = rdf32(r6);
        r6 += 4u;
        r0 = 4u;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr0 = fr10;
        fr7 = rdf32(r6);
        r6 += 4u;
        fr5 = fr5 + fr0 * fr9;
        fr6 = rdf32(r4);
        r4 += 4u;
        fr11 = rdf32(r5);
        r5 += 4u;
        fr0 = fr7;
        fr3 = rdf32(r6);
        fr6 = fr6 + fr0 * fr11;
        fr4 = rdf32(r4);
        fr8 = rdf32(r5);
        fr0 = fr3;
        fr4 = fr4 + fr0 * fr8;
        wrf32(r15 + r0, fr3);
        wrf32(r4, fr4);
        r4 -= 4u;
        wrf32(r4, fr6);
        wrf32(r12, fr5);
    }
    /* LAB_8c07516e: epilogue (reads only, plus the register restores) */
    (void)r13;
    (void)r9;
    (void)param_r6;
}
