#include "tc_rt.h"

/* Reinterprets the bits of a u32 as an f32 (no arithmetic). */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } cv;
    cv.u = bits;
    return cv.f;
}

void fn_8c014d84(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args;
    /* r15 at entry is not visible through the runtime API; this is the stack base the frame is built on. */
    u32 sp = 0x8cffe000u;
    /* r15 after sts.l PR,@-r15 and add #-0x20,r15 */
    u32 frame = sp - 0x24u;
    u32 i;

    wr32(frame + 0x00u, param_6);          /* mov.l r4,@r15 */
    wr32(frame + 0x04u, param_7);          /* mov.l r5,@(0x4,r15) */
    wrf32(frame + 0x10u, 0.0f);            /* fldi0 fr3; fmov.s fr3,@r4 (r4 = frame+0x10) */
    wr32(frame + 0x14u, param_1);          /* fmov fr4,@(r0,r4), r0 = 4 */
    wr32(frame + 0x18u, param_2);          /* fmov fr5,@(r0,r4), r0 = 8 */
    wr32(frame + 0x1cu, param_3);          /* fmov fr6,@(r0,r4), r0 = 0xc */
    wr32(frame + 0x08u, param_4);          /* fmov fr7,@(r0,r15), r0 = 8 */
    wr32(frame + 0x0cu, param_5);          /* fmov fr8,@(r0,r15), r0 = 0xc */
    wr32(frame - 0x04u, 0xe0000000u);      /* mov.l r3,@-r15 */

    /* r15 is now frame-4 for the argument setup. */
    args.r[0] = frame + 0x10u;             /* mov r15,r4 ; add #0x10 (via #0x14 delay slot) */
    args.r[1] = frame + 0x08u;             /* mov r15,r5 ; add #0xc */
    args.r[2] = rd32(frame);               /* mov.l @(0x4,r15),r6 */
    args.r[3] = rd32(frame + 0x04u);       /* mov.l @(0x8,r15),r7 */

    args.fr[0] = bits_to_f32(param_1);     /* fr4 */
    args.fr[1] = bits_to_f32(param_2);     /* fr5 */
    args.fr[2] = bits_to_f32(param_3);     /* fr6 */
    args.fr[3] = bits_to_f32(param_4);     /* fr7 */
    args.fr[4] = bits_to_f32(param_5);     /* fr8 */
    args.fr[5] = 0.0f;                     /* fr9..fr11 are not set by the original; not visible here */
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    /* Stack arguments: words at @(0..28,r15) with r15 = frame-4. */
    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(frame - 0x04u + 4u * i);
    }

    tc_call(0x8c0583a6u, &args);           /* jsr @r2 */
}
