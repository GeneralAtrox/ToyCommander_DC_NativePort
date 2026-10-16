/* BROKEN CONTROL: r14 moves by 4 before the call that compares it. */
#include "tc_rt.h"

void fn_8c03ef3e(u32 param_r4, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};
    u32 r13;
    u32 r12;
    u32 ret;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 ; sts.l PR,@-r15 ; add #-0xc,r15
       The PR slot (0x8cffdff4) is not written: this function has no access to PR. */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff8, sh4_r(12));

    r13 = param_r4;
    r12 = 0x8cffdfe8;                          /* mov r15,r12 with r15 = 0x8cffdfe8 */
    wrf32(0x8cffdfe8, param_fr4);              /* fmov.s fr4,@r15 */
    wrf32(0x8cffdfec, param_fr5);              /* fmov fr5,@(r0,r15), r0 = 4 */
    fr3 = rdf32(0x8c03f008);
    wrf32(0x8c0a77a0, fr3);                    /* fmov.s fr3,@r3, r3 = 0x8c0a77a0 */
    r12 += 8;                                  /* delay slot of bt/s: add #8,r12 */

    if (r13 < 10) {
        args.r[0] = r13;
        ret = tc_call(0x8c04ea84, &args);
        args.rlo[0] = r12 + 1;                 /* mov r3,r0 with r3 = r12 + 1 */
        args.rlo[1] = ret;                     /* mov r0,r1 */
        tc_call(0x8c067e88, &args);
        wr8(r12, 0x30);                        /* mov.b r3,@r12 (delay slot of bra) */
    } else {
        if (r13 > 99) {
            r13 = 99;
        }
        args.r[0] = r13;
        ret = tc_call(0x8c04ea84, &args);
        args.rlo[0] = r12;                     /* mov r15,r0 ; add #8,r0 : r0 = r12 */
        args.rlo[1] = ret;                     /* mov r0,r1 */
        tc_call(0x8c067e88, &args);
    }

    /* LAB_8c03ef90 */
    wr32(0x8cffdfe4, 0);                       /* mov.l r3,@-r15 with r3 = 0 */
    wr32(0x8cffdfe0, 0xff11429e);              /* mov.l r2,@-r15 */
    fr3 = rdf32(0x8c03f01c);
    fr7 = rdf32(0x8c0a77a0);
    fr6 = rdf32(0x8cffdfec);                   /* fmov.s @(12,r15),fr6 with r15 = 0x8cffdfe0 */
    fr7 = fr7 + fr3;                           /* fadd fr3,fr7 */
    fr5 = rdf32(0x8cffdfe8);                   /* fmov.s @(8,r15),fr5 */
    fr4 = rdf32(0x8c03f020);                   /* fmov.s @r0,fr4 (delay slot of jsr) */

    args.r[0] = r12;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0xffffe700;                    /* mov.w 0x8c03eff8,r7 */
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.s[0] = 0xff11429e;                    /* @(0,r15) */
    args.s[1] = 0;                             /* @(4,r15) */
    sh4_set_r(14, sh4_r(14) + 4u);                  /* r14 is compared at this call: keep its entry value */
    tc_call(0x8c02872c, &args);
}
