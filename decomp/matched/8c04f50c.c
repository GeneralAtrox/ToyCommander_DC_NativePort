#include "tc_rt.h"

void fn_8c04f50c(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r15;
    u32 r2;
    u32 r3;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* sts.l PR,@-r15 ; add #-0x8,r15 : r15 ends up 12 bytes below the caller's sp.
       The stack base is not an input of this function, so it is the fixed value the original uses. */
    r15 = 0x8cffdff4u;

    /* bsr 0x8c04f380 (no arguments) */
    tc_call(0x8c04f380u, &args);

    r2 = rd32(0x8c0a76c0u);
    wr32(0x8c0a76b8u, r2);

    /* jsr @r2 with r4 = 0x8c0fc0cc, r5 = r15 */
    args.r[0] = 0x8c0fc0ccu;
    args.r[1] = r15;
    tc_call(0x8c06ed0cu, &args);

    r3 = rd32(r15);
    fr2 = 0.0f;                 /* fldi0 fr2 */
    wr32(0x8c0a76c4u, r3);
    r3 = rd32(r15 + 4u);
    wr32(0x8c0a76c8u, r3);

    /* float FPUL,fr3 : FPUL holds the raw r3 bits, converted as a signed int */
    fr3 = (f32)(s32)r3;
    fr4 = fr3;                  /* fmov fr3,fr4 in the delay slot of bf/s */

    /* fcmp/gt fr3,fr2 : T = (fr2 > fr3) = (0.0 > x) */
    if (fr2 > fr3) {
        fr1 = rdf32(0x8c04f5f8u);   /* mova + fmov.s @r0,fr1 */
        fr3 = fr4;
        fr3 = fr3 + fr1;            /* fadd fr1,fr3 */
    } else {
        fr3 = fr4;
    }

    wrf32(0x8c0a76ccu, fr3);
}
