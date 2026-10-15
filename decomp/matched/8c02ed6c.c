#include "tc_rt.h"

/* Fills one call's argument block. fr4..fr8 are the float arguments the original sets; fr9..fr11 are 0.
 * s[i] is the word at @(4*i,r15) for the caller's stack pointer sp at the call. */
static void set_args(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7,
                     f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8, u32 sp)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    a->fr[0] = fr4;
    a->fr[1] = fr5;
    a->fr[2] = fr6;
    a->fr[3] = fr7;
    a->fr[4] = fr8;
    a->fr[5] = 0.0f;
    a->fr[6] = 0.0f;
    a->fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c02ed6c(s32 param_3, u32 param_4)
{
    TcArgs a;
    u32 sp;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = 0;
    u32 pr = 0;
    u32 fpul = 0;
    s32 ftrc = 0;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;

    /* Prologue: push r13..r8 and PR, then r15 -= 0x180. The entry values of r8..r13 and PR
     * are not inputs to this function, so they are stored as 0. */
    sp = 0x8cffe000u;
    sp -= 4u;
    wr32(sp, r13);
    sp -= 4u;
    wr32(sp, r12);
    sp -= 4u;
    wr32(sp, r11);
    sp -= 4u;
    wr32(sp, r10);
    sp -= 4u;
    wr32(sp, r9);
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, pr);
    sp -= 0x180u;

    r4 = (u32)param_3;
    r5 = param_4;
    r11 = r4;
    wr32(sp + 0x14u, r5);

    if (param_3 >= 0 && param_3 <= 7) {
        r4 = 0x8c0a5b3cu;
        r13 = 0xff11429eu;
        r3 = rd32(r4);
        r12 = 1u;
        if (r3 != 0u) {
            /* LAB_8c02eda0 */
            wr32(r4, 0u);
            r4 = 0x8c0a5b38u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c0486e0u, &a);

            r4 = 0x8c0d8414u;
            fr3 = rdf32(r4 + 4u);
            fr2 = rdf32(r4 + 0xcu);
            fr2 = fr2 - fr3;
            r3 = 0x8c0a7314u;
            fr3 = rdf32(r3);
            if (fr3 > fr2) {
                /* LAB_8c02edc0 */
                r10 = 0x8c0cd33cu;
                fr8 = rdf32(0x8c02eeb4u);
                fr7 = rdf32(0x8c02eeb8u);
                fr6 = rdf32(0x8c02eebcu);
                fr5 = rdf32(0x8c02eec0u);
                r5 = rd32(r10 + 0x10u);
                r6 = 0xffffffffu;
                fr4 = rdf32(0x8c02eec4u);
                r7 = 0xffffc001u;
                set_args(&a, r10, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, sp);
                tc_call(0x8c029308u, &a);

                fr8 = rdf32(0x8c02eeb4u);
                fr7 = rdf32(0x8c02eeccu);
                fr6 = rdf32(0x8c02eec4u);
                fr5 = rdf32(0x8c02eed0u);
                fr4 = rdf32(0x8c02eed4u);
                r5 = rd32(r10 + 0x10u);
                r6 = 0xffffffffu;
                r7 = 0x3fffu;
                set_args(&a, r10, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, sp);
                tc_call(0x8c029308u, &a);
            }

            /* LAB_8c02ee02 */
            r3 = 0x8c0a5a88u;
            r2 = rd32(r3);
            if (r2 != 0u) {
                /* LAB_8c02ee0a */
                r2 = 4000u;
                sp -= 4u;
                wr32(sp, r2);
                r7 = 0x5au;
                r5 = 0x172u;
                r4 = 0xc8u;
                r6 = 0x64u;
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c0299a4u, &a);

                r10 = 0x8c0cefa0u;
                r4 = r10 + 0x24u;
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028528u, &a);

                r5 = 0x2710u;
                r6 = 0x7fffu;
                r7 = 0u;
                fr4 = rdf32(0x8c02eee8u);
                r4 = r10 + 0x24u;
                set_args(&a, r4, r5, r6, r7, fr4, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c061180u, &a);

                r2 = 0x8c0a76c4u;
                r5 = rd32(r2);
                r4 = r10;
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c05078cu, &a);

                r4 = 0x5555u;
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028e94u, &a);

                r3 = 0x8c0cf030u;
                r5 = rd32(r3) + 8u;
                r4 = r10;
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028f6au, &a);

                /* LAB_8c02ee5a: push r12, r13 as stack args of 8c02872c */
                r6 = 0u;
                sp -= 4u;
                wr32(sp, r12);
                r5 = r6;
                sp -= 4u;
                wr32(sp, r13);
                r4 = 0x8c0d3cb8u;
                r4 = rd32(r4);
                fr7 = rdf32(0x8c02eeb4u);
                fr6 = rdf32(0x8c02eeccu);
                fr5 = rdf32(0x8c02ef04u);
                fr4 = rdf32(0x8c02ef0cu);
                r7 = 0xffffe700u;
                set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, 0.0f, sp);
                tc_call(0x8c02872cu, &a);
                sp += 0xcu;
            }
        }

        /* LAB_8c02ee7a */
        r3 = 0x8c0a5b00u;
        r2 = rd32(r3);
        if (r2 != 0u && param_3 < 7) {
            /* LAB_8c02ef20 / LAB_8c02ef2a */
            if ((rd32(0x8c0a5a6cu) & 0x8000u) == 0u) {
                /* LAB_8c02ef38 */
                r10 = sp + 0x18u;
                r1 = 0x8c0d35dcu;
                wr32(sp + 0x10u, r1);
                r8 = 0x8c0c902cu;
                r9 = 0xffffc833u;
                r2 = rd32(0x8c0a4110u);
                if ((r2 & 0x8u) != 0u) {
                    /* LAB_8c02ef52 */
                    r1 = rd32(0x8c0a5e58u) << 3;
                    wr32(sp + 0xcu, r1);
                    r3 = rd32(0x8c0a5e54u);
                    r1 = r1 + r3 - 1u;
                    r2 = rd32(r8 + r1 * 80u + 0x4cu);
                    if (r2 != 0u) {
                        /* LAB_8c02ef7c */
                        sp -= 4u;
                        wr32(sp, r12);
                        sp -= 4u;
                        wr32(sp, r13);
                        r5 = 0u;
                        fr7 = rdf32(0x8c02f02cu);
                        fr6 = rdf32(0x8c02f030u);
                        fr5 = rdf32(0x8c02f034u);
                        r4 = rd32(sp + 0x14u);
                        r6 = 1u;
                        r7 = r9;
                        r4 = (r4 + 0x1cu) << 2;
                        r0 = rd32(sp + 0x18u);
                        r4 = rd32(r0 + r4);
                        fr4 = rdf32(0x8c02f038u);
                        set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, 0.0f, sp);
                        tc_call(0x8c02872cu, &a);

                        r4 = rd32(0x8c0a5e58u) << 3;
                        r4 = r4 + rd32(0x8c0a5e54u) - 1u;
                        r4 = r4 * 80u + r8;
                        r4 = rd32(r4 + 0x4cu);
                        r5 = sp + 8u;
                        r6 = sp + 0xcu;
                        r7 = sp + 0x10u;
                        set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                        tc_call(0x8c0163a4u, &a);

                        r2 = rd32(sp + 0x10u);
                        sp -= 4u;
                        wr32(sp, r2);
                        r3 = rd32(sp + 0x10u);
                        sp -= 4u;
                        wr32(sp, r3);
                        r2 = rd32(sp + 0x10u);
                        r3 = 0x8c09f964u;
                        sp -= 4u;
                        wr32(sp, r2);
                        r2 = 0x8c06829cu;
                        sp -= 4u;
                        wr32(sp, r3);
                        r4 = r10;
                        set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                        tc_call(r2, &a);

                        sp -= 4u;
                        wr32(sp, r12);
                        r3 = 0x8c02872cu;
                        r4 = r10;
                        sp -= 4u;
                        wr32(sp, r13);
                        r5 = 0u;
                        fr7 = rdf32(0x8c02f02cu);
                        fr6 = rdf32(0x8c02f04cu);
                        fr5 = rdf32(0x8c02f034u);
                        r6 = 1u;
                        r7 = r9;
                        fr4 = rdf32(0x8c02f038u);
                        set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, 0.0f, sp);
                        tc_call(r3, &a);
                        sp += 0x20u;
                    }
                } else {
                    /* LAB_8c02f050 */
                    r1 = rd32(0x8c0a5abcu) << 3;
                    wr32(sp + 0xcu, r1);
                    r3 = rd32(0x8c0a5ac0u);
                    r1 = r1 + r3;
                    r2 = rd32(r8 + r1 * 80u + 0x4cu);
                    if (r2 != 0u) {
                        /* LAB_8c02f074 */
                        sp -= 4u;
                        wr32(sp, r12);
                        sp -= 4u;
                        wr32(sp, r13);
                        r5 = 0u;
                        fr7 = rdf32(0x8c02f17cu);
                        fr6 = rdf32(0x8c02f180u);
                        fr5 = rdf32(0x8c02f184u);
                        r4 = rd32(sp + 0x14u);
                        r6 = 1u;
                        r7 = r9;
                        r4 = (r4 + 0x1cu) << 2;
                        r0 = rd32(sp + 0x18u);
                        r4 = rd32(r0 + r4);
                        fr4 = rdf32(0x8c02f188u);
                        set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, 0.0f, sp);
                        tc_call(0x8c02872cu, &a);

                        r4 = rd32(0x8c0a5abcu) << 3;
                        r4 = r4 + rd32(0x8c0a5ac0u);
                        r4 = r4 * 80u + r8;
                        r4 = rd32(r4 + 0x4cu);
                        r5 = sp + 8u;
                        r6 = sp + 0xcu;
                        r7 = sp + 0x10u;
                        set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                        tc_call(0x8c0163a4u, &a);

                        r2 = rd32(sp + 0x10u);
                        sp -= 4u;
                        wr32(sp, r2);
                        r3 = rd32(sp + 0x10u);
                        sp -= 4u;
                        wr32(sp, r3);
                        r2 = rd32(sp + 0x10u);
                        r3 = 0x8c09f964u;
                        sp -= 4u;
                        wr32(sp, r2);
                        r2 = 0x8c06829cu;
                        sp -= 4u;
                        wr32(sp, r3);
                        r4 = r10;
                        set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                        tc_call(r2, &a);

                        sp -= 4u;
                        wr32(sp, r12);
                        r3 = 0x8c02872cu;
                        r4 = r10;
                        sp -= 4u;
                        wr32(sp, r13);
                        r5 = 0u;
                        fr7 = rdf32(0x8c02f17cu);
                        fr6 = rdf32(0x8c02f19cu);
                        fr5 = rdf32(0x8c02f184u);
                        r6 = 1u;
                        r7 = r9;
                        fr4 = rdf32(0x8c02f188u);
                        set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, 0.0f, sp);
                        tc_call(r3, &a);
                        sp += 0x20u;
                    }
                }
            }
            /* LAB_8c02f102 */
            wr32(0x8c0a5b00u, 0u);
        }

        /* LAB_8c02f108 */
        r13 = r11 << 2;
        r8 = 0x8c0d02c0u;
        r0 = r13;
        r3 = rd32(r8 + r0);
        if (r3 != 0u) {
            /* LAB_8c02f11c */
            r2 = 0x8c0a5afcu;
            r10 = r11 << 4;
            r9 = rd32(sp + 0x14u) << 2;
            r3 = rd32(r2);
            if (r3 != 0u) {
                /* LAB_8c02f1c4 */
                r1 = 0x8c0d02e0u + r10 + r9;
                r3 = rd32(r1);
                if (r3 != 0u) {
                    /* LAB_8c02f1d0 */
                    r3 = 0x8c0a76c4u;
                    r5 = rd32(r3);
                    r0 = r13;
                    r4 = rd32(r8 + r0);
                    set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                    tc_call(0x8c05078cu, &a);
                }
            } else {
                /* LAB_8c02f12e */
                r4 = r13 + r8;
                wr32(sp + 0x10u, r4);
                r4 = rd32(r4);
                set_args(&a, r4 + 0x24u, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028528u, &a);

                r4 = rd32(sp + 0x10u);
                set_args(&a, rd32(r4), r5, r6, r7, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c0622f6u, &a);

                r2 = 0x8c0d02e0u + r10 + r9;
                r3 = rd32(r2);
                if (r3 != 0u) {
                    /* LAB_8c02f154 */
                    r6 = rd32(0x8c0d02e0u + r10 + r9);
                    r3 = 0x8c0a76c4u;
                    r7 = rd32(r3);
                    r5 = 0x8c0d0360u;
                    r0 = r13;
                    r4 = rd32(r8 + r0);
                    set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                    tc_call(0x8c0286f8u, &a);
                }
                /* LAB_8c02f16c */
                r3 = 0x8c0a5afcu;
                wr32(r3, r12);
            }

            /* LAB_8c02f1de */
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c0286e8u, &a);

            r4 = 0x150u + sp;
            r7 = 0u;
            r6 = 0u;
            r5 = 0u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c0624b6u, &a);

            r4 = sp + 0x174u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c028528u, &a);

            fr3 = rdf32(0x8c02f2f8u);
            wrf32(sp + 0x17cu, fr3);
            fr3 = rdf32(0x8c02f2fcu);
            wrf32(sp + 0x178u, fr3);
            r4 = sp + 0x144u;
            set_args(&a, r4, r5, r6, r7, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c028528u, &a);

            fr5 = rdf32(0x8c02f300u);
            fr4 = rdf32(0x8c02f304u);
            r4 = sp + 0x44u;
            r5 = sp + 0x150u;
            r6 = 0x80000004u;
            r7 = sp + 0x144u;
            set_args(&a, r4, r5, r6, r7, fr4, fr5, 1.0f, 1.0f, 0.0f, sp);
            tc_call(0x8c028660u, &a);

            r4 = sp + 0x44u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c053f18u, &a);

            r2 = 0x8c0fc434u;
            r5 = 0x64u;
            r3 = 0xfa0u;
            r1 = 0xffffff38u;
            sp -= 4u;
            wr32(sp, r3);
            fr3 = rdf32(r2);
            r6 = 0xfau;
            ftrc = sh4_ftrc(fr3);
            r3 = 0x8c0299a4u;
            r7 = (u32)ftrc + r1;
            r4 = 0u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c0299a4u, &a);
            sp += 4u;

            r4 = sp + 0x38u;
            set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c028528u, &a);

            r0 = 0x8c0a6138u;
            r6 = 0x6c77u;
            r7 = 0u;
            r3 = rd32(r0 + r13);
            r0 = 0x8c0a6158u;
            fpul = r3;
            r3 = sp + 0x3cu;
            r5 = 0xfffu;
            fr3 = (f32)(s32)fpul;
            wrf32(sp + 0x3cu, fr3);
            r3 = rd32(r0 + r13);
            fpul = r3;
            r3 = 0x8c061180u;
            fr3 = (f32)(s32)fpul;
            fr4 = fr3;
            r4 = sp + 0x38u;
            set_args(&a, r4, r5, r6, r7, fr4, 0.0f, 0.0f, 0.0f, 0.0f, sp);
            tc_call(0x8c061180u, &a);

            r2 = 0x8c0d02e0u + r10;
            r9 = r9 + r2;
            r3 = rd32(r9);
            r12 = r8;
            if (r3 != 0u) {
                /* LAB_8c02f296 */
                r3 = 0x8c0d03a4u;
                r5 = rd32(r3) + 8u;
                r0 = r13;
                r4 = rd32(r12 + r0);
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028f6au, &a);
            } else {
                /* LAB_8c02f2aa */
                r5 = 0u;
                r0 = r13;
                r4 = rd32(r12 + r0);
                set_args(&a, r4, r5, r6, r7, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sp);
                tc_call(0x8c028f6au, &a);
            }
        }
    }
}
