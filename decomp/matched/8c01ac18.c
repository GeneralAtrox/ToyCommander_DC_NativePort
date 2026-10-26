#include "tc_rt.h"

void fn_8c01ac18(u32 param_1, u32 param_2)
{
    u32 r0 = 0, r3 = 0, r6 = 0, r15 = 0, t = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    r15 = 0x8cffe000u;
    (void)r0; (void)r3; (void)r6; (void)r15; (void)t; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c01ac18  add #-16,r15 */
    r15 -= 16u;
    /* 8c01ac1a  fmov.s @r4,fr4 */
    fr4 = rdf32(param_1);
    /* 8c01ac1c  fldi0 fr2 */
    /* 8c01ac1e  fcmp/gt fr4,fr2 */
    /* 8c01ac20  bf 0x8c01ac28 */
    if ((0.0f) > fr4) {
        /* 8c01ac22  fmov fr4,fr3 */
        fr3 = fr4;
        /* 8c01ac24  bra 0x8c01ac2a; 8c01ac26  fneg fr3 */
        fr3 = -fr3;
    } else {
        /* 8c01ac28  fmov fr4,fr3 */
        fr3 = fr4;
    }
    /* 8c01ac2a  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c01ac2c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c01ac2e  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c01ac30  fmov.s @r5,fr4 */
    fr4 = rdf32(param_2);
    /* 8c01ac32  fcmp/gt fr4,fr2 */
    /* 8c01ac34  bf 0x8c01ac3c */
    if (fr2 > fr4) {
        /* 8c01ac36  fmov fr4,fr3 */
        fr3 = fr4;
        /* 8c01ac38  bra 0x8c01ac3e; 8c01ac3a  fneg fr3 */
        fr3 = -fr3;
    } else {
        /* 8c01ac3c  fmov fr4,fr3 */
        fr3 = fr4;
    }
    /* 8c01ac3e  mov r15,r3 */
    /* 8c01ac40  add #8,r3 */
    r3 = r15 + 8u;
    /* 8c01ac42  mov r3,r6 */
    /* 8c01ac44  mov #12,r0 */
    r0 = 0xcu;
    /* 8c01ac46  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c01ac48  mova @(0x8c01adb0),r0 */
    /* 8c01ac4a  mov.l r3,@(4,r15) */
    wr32(r15 + 4u, r3);
    /* 8c01ac4c  fmov.s @r6+,fr5 */
    fr5 = rdf32(r3);
    r6 = r3 + 4u;
    /* 8c01ac4e  fmul fr5,fr5 */
    fr5 = fr5 * fr5;
    /* 8c01ac50  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c01ac52  fmov fr4,fr0 */
    /* 8c01ac54  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr4, fr4, fr5);
    /* 8c01ac56  fmov fr5,fr4 */
    /* 8c01ac58  fsqrt fr4 */
    fr4 = sh4_fsqrt_rm(fr5);
    /* 8c01ac5a  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c01ac5c  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c01ac5e  fmov.s @r0,fr3 */
    /* 8c01ac60  fcmp/gt fr2,fr3 */
    /* 8c01ac62  bt 0x8c01ac96 */
    /* 8c01ac64  fldi1 fr1 */
    /* 8c01ac66  fcmp/gt fr2,fr1 */
    /* 8c01ac68  bf 0x8c01ac96 */
    if (!(rdf32(0x8c01adb0u) > fr2) && (1.0f) > fr2) {
        /* 8c01ac6a  mov #8,r0 */
        /* 8c01ac6c  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0x8u);
        /* 8c01ac6e  mov #12,r0 */
        /* 8c01ac70  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0xcu);
        /* 8c01ac72  fcmp/gt fr4,fr5 */
        t = fr5 > fr4;
        /* 8c01ac74  bf/s 0x8c01ac7e; 8c01ac76  fldi1 fr3 */
        fr3 = 1.0f;
        if (t) {
            /* 8c01ac78  fmov fr4,fr6 */
            fr6 = fr4;
            /* 8c01ac7a  bra 0x8c01ac82; 8c01ac7c  fdiv fr5,fr6 */
            fr6 = fr6 / fr5;
        } else {
            /* 8c01ac7e  fmov fr5,fr6 */
            /* 8c01ac80  fdiv fr4,fr6 */
            fr6 = fr5 / fr4;
        }
        /* 8c01ac82  fmov fr6,fr0 */
        /* 8c01ac84  fmac fr0,fr6,fr3 */
        fr3 = sh4_fmac(fr6, fr6, fr3);
        /* 8c01ac86  fmov.s @r4,fr2 */
        fr2 = rdf32(param_1);
        /* 8c01ac88  fsqrt fr3 */
        fr3 = sh4_fsqrt_rm(fr3);
        /* 8c01ac8a  fmov fr3,fr4 */
        fr4 = fr3;
        /* 8c01ac8c  fmul fr4,fr2 */
        fr2 = fr2 * fr4;
        /* 8c01ac8e  fmov.s fr2,@r4 */
        wrf32(param_1, fr2);
        /* 8c01ac90  fmov.s @r5,fr3 */
        /* 8c01ac92  fmul fr4,fr3 */
        fr3 = rdf32(param_2) * fr4;
        /* 8c01ac94  fmov.s fr3,@r5 */
        wrf32(param_2, fr3);
    }
    /* 8c01ac96  rts; 8c01ac98  add #16,r15 */
    r15 += 16u;
    return;
}
