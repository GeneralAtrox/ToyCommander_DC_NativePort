#include "tc_rt.h"

void fn_8c016e8e(s32 param_2, s32 param_3, u32 param_4)
{
    /* r15 after the prologue: entry 0x8cffe000 minus 6 saved registers (24) minus the 0x3c frame */
    const u32 sp = 0x8cffdfacu;
    TcArgs args = {0};
    u32 r13 = (u32)param_2;
    u32 r11 = (u32)param_3;
    u32 r9 = param_4;
    u32 r12;
    u32 r10;
    u32 r4;
    u32 r0v;
    s32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* 8c016e9c-8c016eb4 */
    args.r[0] = rd32(r13 + 536u);
    args.r[1] = rd32(r13 + 540u);
    r10 = tc_call(0x8c0394a6u, &args);
    r12 = 0;
    if (r10 != 0) {
        /* 8c016eb6-8c016eee */
        wr32(sp + 48u, rd32(r9));
        wr32(sp + 52u, rd32(r9 + 4u));
        wr32(sp + 56u, rd32(r9 + 8u));
        fr4 = 1.0f;
        args.r[0] = sp + 12u;
        args.fr[0] = fr4;
        tc_call(0x8c0622f6u, &args);
        wr32(sp - 4u, r12);
        wr32(sp - 8u, r12);
        wr32(sp - 12u, r12);
        wr32(sp - 16u, sp + 12u);
        args.r[0] = r10;
        r4 = tc_call(0x8c040f5a, &args);
        args.r[0] = r4;
        args.r[1] = 0;
        args.r[2] = rd32(sp - 16u);
        args.r[3] = 0;
        args.s[0] = rd32(sp - 12u);
        args.s[1] = rd32(sp - 8u);
        args.s[2] = rd32(sp - 4u);
        tc_call(0x8c065df6u, &args);
    }

    /* LAB_8c016ef0 */
    if (rd32(r13 + 576u) != 0) {
        args.r[0] = rd32(r13 + 576u);
        tc_call(0x8c04b202u, &args);
        wr32(r13 + 576u, r12);
    }

    /* LAB_8c016f02 */
    args.r[0] = rd32(r13 + 536u);
    args.r[1] = rd32(r13 + 540u);
    r10 = tc_call(0x8c0395b0u, &args);
    r12 = 1;
    if (r10 != 0) {
        /* LAB_8c016f16 */
        wr32(sp, r9);
        if (rd32(0x8c0a7304u) == 0) {
            /* LAB_8c016f20 */
            wrf32(sp + 4u, 0.0f);
            args.r[0] = r10;
            r4 = tc_call(0x8c040ff2u, &args);
            wr32(sp - 4u, r12);
            fr4 = rdf32(sp + 4u);
            args.r[0] = r4;
            args.r[1] = rd32(sp);
            args.r[2] = 0;
            args.r[3] = 0;
            args.fr[0] = fr4;
            args.s[0] = rd32(sp - 4u);
            tc_call(0x8c04ba3a, &args);
        }
    }

    /* LAB_8c016f40 */
    if (r11 != 0 && (rd32(r11 + 100u) & 0x80u) != 0 && (rd32(r11 + 100u) & r12) != 0) {
        /* LAB_8c016f54 */
        args.r[0] = rd32(r13 + 536u);
        args.r[1] = rd32(r13 + 540u);
        r13 = tc_call(0x8c039608u, &args);
        if (r13 != 0) {
            /* LAB_8c016f66 */
            wr32(sp, r9);
            if (rd32(0x8c0a7304u) == 0) {
                /* LAB_8c016f70 */
                r0v = tc_call(0x8c068220u, &args);
                /* mov r0,r1 ; mov #0x64,r0 (delay slot of jsr 8c067dc0) */
                args.rlo[0] = 0x64u;
                args.rlo[1] = r0v;
                fpul = (s32)tc_call(0x8c067dc0u, &args);
                fr2 = rdf32(0x8c016fecu);
                fr3 = (f32)fpul;
                fr3 = fr3 * fr2;
                wrf32(sp + 8u, fr3);
                args.r[0] = r13;
                r4 = tc_call(0x8c040ff2u, &args);
                wr32(sp - 4u, r12);
                fr4 = rdf32(sp + 8u);
                args.r[0] = r4;
                args.r[1] = rd32(sp);
                args.r[2] = 0;
                args.r[3] = 0;
                args.fr[0] = fr4;
                args.s[0] = rd32(sp - 4u);
                tc_call(0x8c04ba3a, &args);
            }
        }
    }
}
