#include "tc_rt.h"

void fn_8c04f2ac(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 sp;
    u32 b4;
    u32 b5;
    u32 b6;
    s32 fpul;
    f32 fr0;
    f32 fr2;
    f32 fr3;

    /* r15 after "add #-0xc,r15": base of the 12-byte local buffer. */
    sp = 0x8cffdff0u;

    tc_call(0x8c0b427cu, &args);

    /* r4 = r15 (the local buffer) for the second call. */
    args.r[0] = sp;
    tc_call(0x8c0b42a6u, &args);

    b4 = rd8(sp + 4u);
    b5 = rd8(sp + 5u);
    b6 = rd8(sp + 6u);

    fr3 = (f32)(s32)b4;                 /* float FPUL,fr3 (FPUL = b4) */
    fpul = (s32)b5;                     /* lds r3,FPUL */
    fr0 = rdf32(0x8c04f344u);           /* fmov.s @r0,fr0 */
    fr2 = (f32)fpul;                    /* float FPUL,fr2 */
    fr2 = fr2 * fr0;                    /* fmul fr0,fr2 */
    fr0 = rdf32(0x8c04f348u);           /* fmov.s @r0,fr0 */
    fr2 = (fr0 * fr3) + fr2;            /* fmac fr0,fr3,fr2 */
    fpul = sh4_ftrc(fr2);               /* ftrc fr2,FPUL */

    /* sts FPUL,r4 ; delay slot: add r0,r4 with r0 = b6 */
    args.r[0] = (u32)fpul + b6;
    tc_call(0x8c0682d8u, &args);
}
