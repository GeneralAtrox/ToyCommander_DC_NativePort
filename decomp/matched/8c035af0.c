#include "tc_rt.h"

/* Stack words @(0,r15)..@(28,r15) at a call, with guest r15 = base at that call. */
static void set_stack_args(TcArgs *args, u32 base)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(base + 4u * i);
    }
}

void fn_8c035af0(s32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    /* sp = guest r15 inside the body (entry r15 minus the 28-byte frame). */
    u32 sp = 0x8cffe000u - 28u;
    u32 r11 = param_3;
    u32 r12;
    u32 r13;
    u32 r2;
    u32 flags;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 x;
    f32 y;
    f32 z;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    wr32(sp + 8u, param_4);                 /* mov.l r6,@(0x8,r15) */
    if (param_5 != 0) {
        r12 = sp + 4u;                      /* mov r15,r12 ; add #4,r12 */
    } else {
        r12 = 0u;                           /* mov #0,r12 */
    }

    r13 = rd32((u32)param_2 + 0x10cu);
    flags = rd32(rd32((u32)param_2 + 0x100u));
    if ((flags & 0xau) != 0u) {
        r2 = rd32(r13 + 0x144u);
        if (r2 == 0u) {
            fr2 = rdf32(r13 + 0x168u);
            if (0.0f > fr2) {
                x = rdf32(r11);
                y = rdf32(r11 + 4u);
                z = rdf32(r11 + 8u);
                wrf32(r11 + 8u, -z);
                wrf32(r11 + 4u, -y);
                wrf32(r11, -x);
            }
        }
    }

    r2 = rd32(sp + 8u);                     /* mov.l @(0x8,r15),r2 */
    wr32(sp - 4u, r2);                      /* mov.l r2,@-r15 : 5th argument on the stack */
    args.r[0] = r12;
    args.r[1] = sp;
    args.r[2] = r11;
    args.r[3] = r13 + 0xd8u;
    set_stack_args(&args, sp - 4u);         /* r15 is sp-4 at the jsr */
    tc_call(0x8c0126ecu, &args);

    r2 = rd32(sp);                          /* add #4,r15 ; mov.l @r15,r2 */
    fr2 = rdf32(0x8c035c64u);               /* mova + fmov.s @r0,fr2 (literal pool float) */
    fr3 = (f32)(s32)r2;                     /* lds r2,FPUL ; float FPUL,fr3 */
    fr4 = fr3;
    fr4 = fr4 * fr2;                        /* fmul fr2,fr4 (delay slot of bsr) */
    args.fr[0] = fr4;
    set_stack_args(&args, sp);              /* r15 is sp after add #4 */
    fr0 = tc_callf(0x8c035ad4u, &args);
    wrf32(r13 + 0x15cu, fr0);              /* fmov fr0,@(r0,r13) (delay slot of bt/s) */

    if (r12 != 0u) {
        r2 = rd32(sp + 4u);                 /* mov.l @(0x4,r15),r2 */
        fr2 = rdf32(0x8c035c64u);
        fr3 = (f32)(s32)r2;
        fr4 = fr3;
        fr4 = fr4 * fr2;
        args.fr[0] = fr4;
        set_stack_args(&args, sp);
        fr0 = tc_callf(0x8c035ad4u, &args);
        wrf32(r13 + 0x160u, fr0);
    }
}
