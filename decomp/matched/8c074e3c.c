#include "tc_rt.h"

void fn_8c074e3c(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r1;
    u32 r11;
    u32 r2;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    r4 = (u32)param_r4;
    r5 = param_r5;
    r6 = param_r6;
    fr0 = param_fr4;

    /* mov.l r11,@-r15 ; add #-4,r15 */
    wr32(0x8cffdffcu, sh4_r(11));

    /* mov r5,r7 ; mov r6,r1 */
    r7 = r5;
    r1 = r6;

    /* mov r4,r11 ; add #0x14,r11 ; mov r11,r2 ; add #8,r2 */
    r11 = r4 + 0x14u;
    r2 = r11 + 0x8u;

    /* mov.l r6,@r15 */
    wr32(0x8cffdff8u, r6);

    fr10 = rdf32(r7);
    r7 = r7 + 4u;
    fr8 = rdf32(r1);
    r1 = r1 + 4u;
    fr9 = rdf32(r7);
    r7 = r7 + 4u;
    fr7 = rdf32(r1);
    r1 = r1 + 4u;

    fr8 = fr8 - fr10;
    fr6 = rdf32(r7);
    fr5 = rdf32(r1);
    fr7 = fr7 - fr9;
    fr5 = fr5 - fr6;

    fr10 = fr10 + fr0 * fr8;
    fr9 = fr9 + fr0 * fr7;
    fr6 = fr6 + fr0 * fr5;

    wrf32(r2, fr6);
    r2 = r2 - 4u;
    wrf32(r2, fr9);
    wrf32(r11, fr10);

    /* fmov.s @(r0,r5),fr5 with r0 = 0xc ; fmov.s @(r0,r6),fr3 */
    fr5 = rdf32(r5 + 0xcu);
    fr3 = rdf32(r6 + 0xcu);

    /* mov #0x10,r0 ; fmov fr5,fr2 ; fsub fr5,fr3 ; fmac fr0,fr3,fr2 ; fmov fr2,@(r0,r4) */
    fr2 = fr5;
    fr3 = fr3 - fr5;
    fr2 = fr2 + fr0 * fr3;
    wrf32(r4 + 0x10u, fr2);

    /* add #4,r15 ; mov.l @r15+,r11 */
    r11 = rd32(0x8cffdffcu);
}
