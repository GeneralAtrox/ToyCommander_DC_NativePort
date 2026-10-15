#include "tc_rt.h"

void fn_8c0518c6(s32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9, f32 param_fr10, f32 param_fr11)
{
    TcArgs args = {0};
    u32 sp;
    u32 r4;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r11;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    /* r15 after the prologue: 0x8cffe000 - 0x14 (saved registers) - 0x7c (frame).
     * The saved r10-r13 and PR are not modelled: their entry values are not inputs. */
    sp = 0x8cffe000u - 0x14u - 0x7cu;
    wrf32(sp + 0x54u, param_fr4);
    wrf32(sp + 0x58u, param_fr5);
    wrf32(sp + 0x5cu, param_fr6);
    wrf32(sp + 0x60u, param_fr7);
    wrf32(sp + 0x34u, param_fr8);
    wrf32(sp + 0x3cu, param_fr9);
    wrf32(sp + 0x40u, param_fr10);
    wrf32(sp + 0x38u, param_fr11);

    r4 = (u32)param_r4;
    if (r4 == 0u) {
        return;
    }

    r6 = rd32(r4 + 0x34u);
    if (r6 != 0u) {
        /* r12 = r4 is nonzero here, so the tst/bt guard around the call never skips it. */
        wr32(0x8c0fc5c8u, r4);
        args.r[0] = 0x8c0fc5bcu;
        tc_call(0x8c0553fcu, &args);
        r3 = 0x8c0a77a4u;
    } else {
        wr32(0x8c0fc548u, r4);
        args.r[0] = 0x8c0fc53cu;
        tc_call(0x8c0553fcu, &args);
        r3 = 0x8c0a77a0u;
    }

    /* 8c051958 */
    fr3 = rdf32(r3);
    wrf32(sp, fr3);

    fr3 = rdf32(0x8c051b80u);
    fr4 = rdf32(sp + 0x54u);
    fr4 = fr4 + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(sp + 0x48u, fr0);

    fr3 = rdf32(0x8c051b80u);
    fr4 = rdf32(sp + 0x58u);
    fr4 = fr4 + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(sp + 0x44u, fr0);

    fr3 = rdf32(0x8c051b80u);
    fr4 = rdf32(sp + 0x5cu);
    fr4 = fr4 + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(sp + 0x50u, fr0);

    fr3 = rdf32(0x8c051b80u);
    fr4 = rdf32(sp + 0x60u);
    fr4 = fr4 + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(sp + 0x4cu, fr0);

    /* 8c05199a: build the struct at sp+0x6c and the first 8c0583a6 call. */
    r4 = sp;
    fr4 = rdf32(sp + 0x3cu);
    fr5 = rdf32(sp + 0x34u);
    fr3 = rdf32(sp + 0x0u);
    r4 = sp + 0x6cu;
    r11 = 0xff000000u;
    wrf32(sp + 0xcu, fr3);
    fr3 = rdf32(sp + 0x44u);
    r7 = r11;
    wrf32(sp + 0x10u, fr3);
    fr3 = rdf32(sp + 0x48u);
    wrf32(sp + 0x14u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x14u);
    wrf32(r4 + 0x4u, fr2);
    fr3 = rdf32(sp + 0x10u);
    wrf32(r4 + 0x8u, fr3);
    fr3 = rdf32(sp + 0xcu);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x64u, fr5);
    wrf32(sp + 0x68u, fr4);

    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    r5 = sp + 0x68u;
    r4 = sp + 0x70u;
    r6 = 0xffffffffu;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = 0xe0000000u;
    tc_call(0x8c0583a6u, &args);

    /* 8c0519fa: second struct and second 8c0583a6 call (sp = F-4 before its push). */
    r4 = sp;
    fr5 = rdf32(sp + 0x40u);
    fr4 = rdf32(sp + 0x44u);
    fr3 = rdf32(sp + 0x4u);
    r4 = sp + 0x70u;
    r7 = r11;
    wrf32(sp + 0x2cu, fr3);
    fr3 = rdf32(sp + 0x48u);
    wrf32(sp + 0x30u, fr3);
    fr3 = rdf32(sp + 0x54u);
    wrf32(sp + 0x8u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x8u);
    wrf32(r4 + 0x4u, fr2);
    fr3 = rdf32(sp + 0x30u);
    wrf32(r4 + 0x8u, fr3);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x68u, fr4);
    wrf32(sp + 0x6cu, fr5);

    r6 = 0xffffffffu;
    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    r5 = sp + 0x6cu;
    r4 = sp + 0x74u;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = 0xe0000000u;
    tc_call(0x8c0583a6u, &args);

    /* 8c051a52: third struct and third 8c0583a6 call (sp = F-8 before its push). */
    r4 = sp;
    fr5 = rdf32(sp + 0x40u);
    fr4 = rdf32(sp + 0x3cu);
    fr3 = rdf32(sp + 0x8u);
    r4 = sp + 0x74u;
    r7 = r11;
    wrf32(sp + 0x10u, fr3);
    fr3 = rdf32(sp + 0x54u);
    wrf32(sp + 0x2cu, fr3);
    fr3 = rdf32(sp + 0x50u);
    wrf32(sp + 0x38u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x38u);
    wrf32(r4 + 0x4u, fr2);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(r4 + 0x8u, fr3);
    fr3 = rdf32(sp + 0x10u);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x6cu, fr4);
    wrf32(sp + 0x70u, fr5);

    r6 = 0xffffffffu;
    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    r5 = sp + 0x70u;
    r4 = sp + 0x78u;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = 0xe0000000u;
    tc_call(0x8c0583a6u, &args);

    /* 8c051aaa: fourth struct and fourth 8c0583a6 call (sp = F-12 before its push). */
    r4 = sp;
    fr5 = rdf32(sp + 0x44u);
    fr4 = rdf32(sp + 0x4cu);
    fr3 = rdf32(sp + 0xcu);
    r4 = sp + 0x78u;
    r7 = r11;
    wrf32(sp + 0x2cu, fr3);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x28u, fr3);
    fr3 = rdf32(sp + 0x5cu);
    wrf32(sp + 0x24u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x24u);
    wrf32(r4 + 0x4u, fr2);
    fr3 = rdf32(sp + 0x28u);
    wrf32(r4 + 0x8u, fr3);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x70u, fr4);
    wrf32(sp + 0x74u, fr5);

    r6 = 0xffffffffu;
    r3 = 0xf0000000u;
    sp = sp - 4u;
    wr32(sp, r3);
    r5 = sp + 0x74u;
    r4 = sp + 0x7cu;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = r3;
    tc_call(0x8c0583a6u, &args);
    sp = sp + 0x10u;
}
