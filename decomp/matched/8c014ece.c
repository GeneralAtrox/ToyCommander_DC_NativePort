#include "tc_rt.h"

void fn_8c014ece(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 r5 = (u32)param_r5;
    u32 r6;
    u32 sp;
    u8 b;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;

    /* Prologue: sts.l PR / mov.l r13, r12, r11 pushes below r15 (entry r15 = 0x8cffe000).
       The caller's values of those registers are not visible to this function. */
    sp = 0x8cffe000u;
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 0u);
    wr32(sp - 12u, 0u);
    wr32(sp - 16u, 0u);
    sp = sp - 0x74u;

    /* 8c014ed8..8c014ee6: spill fr4..fr8 into the frame */
    wrf32(sp + 0x38u, param_fr4);
    wrf32(sp + 0x3cu, param_fr5);
    wrf32(sp + 0x34u, param_fr6);
    wrf32(sp + 0x40u, param_fr7);
    wrf32(sp + 0x00u, param_fr8);

    /* 8c014eec..8c014efc: set bit 3 of byte +0, store r5 at +0xc, load r6 */
    wr8(param_r4, (u8)(rd8(param_r4) | 0x8u));
    wr32(param_r4 + 0xcu, r5);
    if (r5 == 0u) {
        r6 = 0u;
    } else {
        r6 = rd32(r5 + 0x34u);
    }

    /* 8c014efe..8c014f0e: byte +0xa, bit 3 cleared if r6 != 0, set if r6 == 0 */
    if (r6 != 0u) {
        b = (u8)(rd8(param_r4 + 0xau) & 0xf7u);
    } else {
        b = (u8)(rd8(param_r4 + 0xau) | 0x8u);
    }
    fr4 = 1.0f;
    fr5 = 1.0f;
    wr8(param_r4 + 0xau, b);

    /* 8c014f10..8c014f22: fr4 = fr4 + fr4 (delay slot), then store at frame +0x48 */
    fr4 = fr4 + fr4;
    if ((rd8(param_r4 + 0xau) & 0x4u) == 0u) {
        wrf32(sp + 0x48u, fr5);
    } else {
        wrf32(sp + 0x48u, fr4);
    }

    /* 8c014f26..8c014f40: store at frame +0x44, chosen by bit 1 of byte +0xa */
    if ((rd8(param_r4 + 0xau) & 0x2u) == 0u) {
        wrf32(sp + 0x44u, fr5);
    } else {
        wrf32(sp + 0x44u, fr4);
    }

    /* 8c014f44: jsr 8c0553fc, r4 = param_r4 */
    {
        TcArgs a = {0};
        a.r[0] = param_r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = param_fr6;
        a.fr[3] = param_fr7;
        a.fr[4] = param_fr8;
        tc_call(0x8c0553fcu, &a);
    }

    /* 8c014f4a..8c014f94: build the argument block at sp+0x54 and sp+0x58..+0x60 */
    fr3 = rdf32(sp + 0x00u);
    wrf32(sp + 0x04u, fr3);
    fr3 = rdf32(sp + 0x3cu);
    wrf32(sp + 0x08u, fr3);
    fr3 = rdf32(sp + 0x38u);
    wrf32(sp + 0x0cu, fr3);
    fr4 = 0.0f;
    fr3 = 0.0f;
    wrf32(sp + 0x54u, fr3);
    fr2 = rdf32(sp + 0x0cu);
    fr5 = 0.0f;
    wrf32(sp + 0x58u, fr2);
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x5cu, fr3);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x60u, fr3);
    wrf32(sp + 0x4cu, fr5);
    wrf32(sp + 0x50u, fr4);

    /* 8c014f94: push r11 = 0xe0000000, jsr 8c0583a6 */
    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    {
        TcArgs a = {0};
        a.r[0] = sp + 0x58u;
        a.r[1] = sp + 0x50u;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0xff000000u;
        a.s[0] = rd32(sp);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = param_fr6;
        a.fr[3] = param_fr7;
        a.fr[4] = param_fr8;
        tc_call(0x8c0583a6u, &a);
    }

    /* 8c014fa2..8c014fea: second argument block (r15 = sp, one push deep) */
    fr5 = rdf32(sp + 0x4cu);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x20u, fr3);
    fr3 = rdf32(sp + 0x40u);
    fr4 = 0.0f;
    wrf32(sp + 0x30u, fr3);
    fr3 = rdf32(sp + 0x38u);
    wrf32(sp + 0x34u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x58u, fr3);
    fr2 = rdf32(sp + 0x34u);
    wrf32(sp + 0x5cu, fr2);
    fr3 = rdf32(sp + 0x30u);
    wrf32(sp + 0x60u, fr3);
    fr3 = rdf32(sp + 0x20u);
    wrf32(sp + 0x64u, fr3);
    wrf32(sp + 0x50u, fr5);
    wrf32(sp + 0x54u, fr4);

    /* 8c014fec: push r11 = 0xe0000000, jsr 8c0583a6 */
    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    {
        TcArgs a = {0};
        a.r[0] = sp + 0x5cu;
        a.r[1] = sp + 0x54u;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0xff000000u;
        a.s[0] = rd32(sp);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = param_fr6;
        a.fr[3] = param_fr7;
        a.fr[4] = param_fr8;
        tc_call(0x8c0583a6u, &a);
    }

    /* 8c014ff8..8c015048: third argument block */
    fr5 = rdf32(sp + 0x4cu);
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x30u, fr3);
    fr3 = rdf32(sp + 0x48u);
    fr4 = 0.0f;
    wrf32(sp + 0x2cu, fr3);
    fr3 = rdf32(sp + 0x40u);
    wrf32(sp + 0x28u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x5cu, fr3);
    fr2 = rdf32(sp + 0x28u);
    wrf32(sp + 0x60u, fr2);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(sp + 0x64u, fr3);
    fr3 = rdf32(sp + 0x30u);
    wrf32(sp + 0x68u, fr3);
    wrf32(sp + 0x54u, fr4);
    wrf32(sp + 0x58u, fr5);

    /* 8c015042: push r11 = 0xe0000000, jsr 8c0583a6 */
    sp = sp - 4u;
    wr32(sp, 0xe0000000u);
    {
        TcArgs a = {0};
        a.r[0] = sp + 0x60u;
        a.r[1] = sp + 0x58u;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0xff000000u;
        a.s[0] = rd32(sp);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = param_fr6;
        a.fr[3] = param_fr7;
        a.fr[4] = param_fr8;
        tc_call(0x8c0583a6u, &a);
    }

    /* 8c01504e..8c0150a6: fourth argument block */
    fr5 = rdf32(sp + 0x50u);
    fr4 = rdf32(sp + 0x54u);
    fr3 = rdf32(sp + 0x0cu);
    wrf32(sp + 0x24u, fr3);
    fr3 = rdf32(sp + 0x4cu);
    wrf32(sp + 0x20u, fr3);
    fr3 = rdf32(sp + 0x40u);
    wrf32(sp + 0x1cu, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x60u, fr3);
    fr2 = rdf32(sp + 0x1cu);
    wrf32(sp + 0x64u, fr2);
    fr3 = rdf32(sp + 0x20u);
    wrf32(sp + 0x68u, fr3);
    fr3 = rdf32(sp + 0x24u);
    wrf32(sp + 0x6cu, fr3);
    wrf32(sp + 0x58u, fr4);
    wrf32(sp + 0x5cu, fr5);

    /* 8c015096..8c0150a4: push r3 = 0xf0000000, jsr 8c0583a6 */
    sp = sp - 4u;
    wr32(sp, 0xf0000000u);
    {
        TcArgs a = {0};
        a.r[0] = sp + 0x64u;
        a.r[1] = sp + 0x5cu;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0xff000000u;
        a.s[0] = rd32(sp);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = param_fr6;
        a.fr[3] = param_fr7;
        a.fr[4] = param_fr8;
        tc_call(0x8c0583a6u, &a);
    }

    /* 8c0150a8..8c0150b2: epilogue. It pops PR and r11..r13 from the frame and rts;
       it writes no guest memory, so nothing is emitted. */
}
