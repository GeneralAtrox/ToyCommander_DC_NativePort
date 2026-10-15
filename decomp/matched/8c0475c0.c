#include "tc_rt.h"

/* Call with integer args r4..r7 and float arg fr4. Registers the original does not set for this call are zero. */
static u32 call_u(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4)
{
    TcArgs args;
    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    args.fr[0] = f4;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    return tc_call(target, &args);
}

/* Same, for a callee that returns a float in fr0. */
static f32 call_f(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs args;
    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    return tc_callf(target, &args);
}

void fn_8c0475c0(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    /* sp is r15 after the prologue (entry r15 0x8cffe000, minus 7 pushes and the 0xb8 frame).
       Frame slots sp+off live in guest memory.
       The register pushes of the prologue are not modelled: their values are not inputs. */
    u32 sp = 0x8cffdf2cu;
    u32 r10 = param_r4;
    u32 r13 = 0u;
    u32 r9 = 0u;
    u32 r11 = 0u;
    u32 r8 = 0u;
    u32 r5 = 0u;
    u32 r3 = 0u;
    u32 p = 0u;
    u32 idx = 0u;
    u32 node = 0u;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 c1 = 0.0f;

    /* 8c0475c0..8c0475e4 */
    wr32(sp + 0x04u, param_r5);
    wrf32(sp + 0x00u, param_fr4);
    wr32(sp + 0x30u, param_r6);
    wrf32(sp + 0x38u, param_fr5);
    fr2 = rdf32(sp + 0x00u);
    fr3 = 0.0f;
    if (!(fr2 > fr3)) {
        return;
    }

    /* 8c0475ea */
    r13 = rd32(sp + 0x04u);
    fr4 = rdf32(sp + 0x00u);
    wr32(sp + 0x3cu, sp + 0x8cu);
    call_u(0x8c034396u, sp + 0x8cu, r13, 0u, 0u, fr4);
    call_u(0x8c0447d0u, sp + 0x68u, 0u, 0u, 0u, fr4);
    call_u(0x8c044840u, sp + 0xa0u, r13, sp + 0x68u, 0u, 0.0f);
    call_u(0x8c044820u, sp + 0xacu, r13, sp + 0x68u, 0u, 0.0f);

    /* 8c047620..8c04762e */
    r11 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(sp + 0x34u, r11 + 0xacu);

    /* 8c047630..8c047688: six float range checks, any failure returns */
    fr3 = rdf32(r11 + 0x18u);
    fr2 = rdf32(sp + 0xa0u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r11 + 0x1cu);
    fr2 = rdf32(sp + 0xa4u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r11 + 0x20u);
    fr2 = rdf32(sp + 0xa8u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r11 + 0x0cu);
    fr2 = rdf32(sp + 0xacu);
    if (!(fr2 > fr3)) {
        return;
    }
    fr3 = rdf32(r11 + 0x10u);
    fr2 = rdf32(sp + 0xb0u);
    if (!(fr2 > fr3)) {
        return;
    }
    fr3 = rdf32(r11 + 0x14u);
    fr2 = rdf32(sp + 0xb4u);
    if (!(fr2 > fr3)) {
        return;
    }

    /* 8c04768e */
    r8 = sp + 0x74u;
    call_u(0x8c04494eu, r8, sp + 0xa0u, 0u, 0u, 0.0f);
    if (rd32(sp + 0x74u) == rd32(sp + 0x80u)) {
        return;
    }
    if (rd32(sp + 0x78u) == rd32(sp + 0x84u)) {
        return;
    }
    if (rd32(sp + 0x7cu) == rd32(sp + 0x88u)) {
        return;
    }

    /* 8c0476cc */
    call_u(0x8c044860u, 0u, 0u, 0u, 0u, 0.0f);
    r5 = rd32(r11 + 0x3cu);
    wr32(sp + 0x10u, rd32(r11 + 0x40u) * r5);
    wr32(sp + 0x18u, rd32(r8 + 0x08u) * rd32(sp + 0x10u));
    wr32(sp + 0x2cu, rd32(r8 + 0x04u) * r5);
    wr32(sp + 0x14u, rd32(r8 + 0x08u));

    /* 8c0476f0 / 8c047976: outer loop over i */
    while ((s32)rd32(sp + 0x14u) < (s32)rd32(r8 + 0x14u)) {
        /* 8c0476f4 */
        wr32(sp + 0x20u, rd32(sp + 0x2cu));
        wr32(sp + 0x1cu, rd32(r8 + 0x04u));

        /* 8c04795c: loop over j */
        while ((s32)rd32(sp + 0x1cu) < (s32)rd32(r8 + 0x10u)) {
            /* 8c0476fe */
            wr32(sp + 0x0cu, rd32(r8));

            /* 8c047942: loop over k */
            while ((s32)rd32(sp + 0x0cu) < (s32)rd32(r8 + 0x0cu)) {
                /* 8c047738: node index and list walk */
                idx = rd32(sp + 0x0cu) + rd32(sp + 0x18u) + rd32(sp + 0x20u);

                for (node = rd32(rd32(sp + 0x34u) + idx * 12u); node != 0u; node = rd32(node)) {
                    /* 8c047750 */
                    if (rd32(node + 0x08u) != 1u) {
                        continue;
                    }
                    r13 = rd32(node + 0x04u);

                    /* 8c04775a..8c04776a */
                    if (rd32(r13 + 0x6cu) == rd32(r11)) {
                        continue;
                    }
                    wr32(r13 + 0x6cu, rd32(r11));
                    if (r13 == r10) {
                        continue;
                    }

                    /* 8c047776..8c047788 */
                    if ((rd32(r13 + 0x64u) & 0x2u) != 0u) {
                        continue;
                    }
                    if ((rd32(r13 + 0x64u) & 0x4u) == 0u) {
                        continue;
                    }

                    /* 8c04778e..8c0477b0 */
                    wr32(sp + 0x08u, rd32(r13 + 0x108u));
                    call_u(0x8c0447d0u, sp + 0x68u, 0u, 0u, 0u, 0.0f);
                    if (call_u(0x8c05fcd4u, sp + 0x4cu, rd32(sp + 0x3cu), sp + 0x68u, rd32(sp + 0x08u), 0.0f) == 0u) {
                        continue;
                    }

                    /* 8c0477b6..8c0477c8 */
                    wr32(rd32(r13 + 0x10cu) + 0xb8u, r10);
                    if ((rd32(r13 + 0x64u) & 0x20u) == 0u) {
                        continue;
                    }

                    /* 8c0477cc..8c0477ea */
                    r9 = rd32(r13 + 0x108u);
                    wr32(sp + 0x24u, rd32(r13 + 0x10cu));
                    call_u(0x8c044840u, sp + 0x68u, sp + 0x4cu, rd32(sp + 0x04u), 0u, 0.0f);
                    call_u(0x8c061344u, sp + 0x68u, sp + 0x68u, 0u, 0u, 0.0f);

                    /* 8c0477f0..8c047806 */
                    fr4 = call_f(0x8c05ff2cu, rd32(sp + 0x08u), sp + 0x40u, rd32(sp + 0x04u), sp + 0x68u);
                    fr3 = rdf32(sp + 0x00u);
                    if (fr3 > fr4) {
                        /* 8c04780a..8c04781a */
                        c1 = rdf32(0x8c047890u);
                        if (c1 > fr3) {
                            fr4 = 1.0f;
                            wrf32(sp + 0x28u, fr4);
                        } else {
                            fr3 = rdf32(sp + 0x00u);
                            fr2 = rdf32(sp + 0x00u);
                            fr3 = fr3 - fr4;
                            fr3 = fr3 / fr2;
                            wrf32(sp + 0x28u, fr3);
                        }

                        /* 8c047826 */
                        if ((rd32(r13 + 0x64u) & 0x200u) == 0u) {
                            /* 8c04782e..8c04783c */
                            fr2 = rdf32(sp + 0x28u);
                            r3 = rd32(sp + 0x30u);
                            fr3 = (f32)(s32)r3;
                            fr3 = fr3 * fr2;
                            r3 = (u32)sh4_ftrc(fr3);
                            wr32(sp + 0x08u, r3);

                            if ((s32)r3 > 0) {
                                /* 8c047844..8c047870 */
                                call_u(0x8c040482u, r13, r10, 0u, 0u, 0.0f);
                                call_u(0x8c049704u, r13, rd32(sp + 0x08u), 0u, 0u, 0.0f);
                                p = rd32(sp + 0x24u);
                                wr32(p + 0x100u, rd32(p + 0x100u) - rd32(sp + 0x08u));
                                wr32(r13 + 0x64u, rd32(r13 + 0x64u) | 0x4000u);
                                wr32(r13, rd32(0x8c0a76c4u));
                            }
                        }
                    } else {
                        /* 8c0478a0..8c0478d2 */
                        if ((rd32(r13 + 0x64u) & 0x200u) == 0u) {
                            /* 8c0478a8..8c0478d0 */
                            call_u(0x8c049704u, r13, 10u, 0u, 0u, 0.0f);
                            call_u(0x8c040482u, r13, r10, 0u, 0u, 0.0f);
                            p = rd32(sp + 0x24u);
                            wr32(p + 0x100u, rd32(p + 0x100u) - 10u);
                            wr32(r13 + 0x64u, rd32(r13 + 0x64u) | 0x4000u);
                            wr32(r13, rd32(0x8c0a76c4u));
                        }
                        fr4 = rdf32(0x8c0479acu);
                        wrf32(sp + 0x28u, fr4);
                    }

                    /* 8c0478da: test 0x114 flags of r9 */
                    if ((rd32(r9 + 0x114u) & 0x6u) != 0u) {
                        continue;
                    }

                    /* 8c0478e4..8c047910 */
                    wr32(r13 + 0x68u, rd32(r13 + 0x68u) | 0x1u);
                    wr32(r9 + 0x114u, rd32(r9 + 0x114u) & 0xfffffffeu);
                    fr4 = rdf32(0x8c0479b0u);
                    fr3 = rdf32(sp + 0x28u);
                    fr2 = rdf32(sp + 0x38u);
                    fr1 = fr4;
                    fr2 = fr2 * fr3;
                    fr4 = fr2;
                    fr4 = fr4 * fr1;
                    fr2 = 0.0f;
                    if (!(fr4 > fr2)) {
                        continue;
                    }

                    /* 8c047912..8c047928 */
                    call_u(0x8c044806u, sp + 0x68u, sp + 0x58u, 0u, 0u, fr4);
                    call_u(0x8c05a90au, r9, sp + 0x4cu, sp + 0x68u, 0u, 0.0f);
                }

                /* 8c04793c */
                wr32(sp + 0x0cu, rd32(sp + 0x0cu) + 1u);
            }

            /* 8c04794e */
            wr32(sp + 0x1cu, rd32(sp + 0x1cu) + 1u);
            wr32(sp + 0x20u, rd32(sp + 0x20u) + rd32(r11 + 0x3cu));
        }

        /* 8c047968 */
        wr32(sp + 0x14u, rd32(sp + 0x14u) + 1u);
        wr32(sp + 0x18u, rd32(sp + 0x18u) + rd32(sp + 0x10u));
    }
}
