#include "tc_rt.h"

void fn_8c075768(s32 param_1, u32 param_2)
{
    u32 r14_old;
    u32 r14_new;
    u32 r6;
    u32 r4;
    u32 r5;
    f32 fr1v;
    f32 fr2v;
    f32 fr3v;
    f32 fr4v;
    f32 fr5v;
    f32 fr6v;
    f32 fr7v;

    /* mov.l 0x8c0fc3b0 -> r1; fmov.s @r1,fr4 */
    fr4v = rdf32(0x8c0fc3b0u);
    sh4_set_fr(4, fr4v);

    /* add #0x20,r14 ; add #0x4,r4 ; mov r14,r6 */
    r14_old = sh4_r(14);
    r14_new = r14_old + 0x20u;
    sh4_set_r(14, r14_new);
    r4 = (u32)param_1 + 4u;
    r6 = r14_new;

    /* fmov.s @r5+,fr5 ; fmov.s @r5+,fr6 ; fmov.s @r5,fr7 */
    r5 = param_2;
    fr5v = rdf32(r5);
    r5 = r5 + 4u;
    sh4_set_fr(5, fr5v);
    fr6v = rdf32(r5);
    r5 = r5 + 4u;
    sh4_set_fr(6, fr6v);
    fr7v = rdf32(r5);
    sh4_set_fr(7, fr7v);

    /* fmov.s @r4+,fr1 ; fmov.s @r4+,fr2 ; fmov.s @r4,fr3 */
    fr1v = rdf32(r4);
    r4 = r4 + 4u;
    sh4_set_fr(1, fr1v);
    fr2v = rdf32(r4);
    r4 = r4 + 4u;
    sh4_set_fr(2, fr2v);
    fr3v = rdf32(r4);
    sh4_set_fr(3, fr3v);

    /* fschg : FPSCR.SZ = 1, fmov moves register pairs */
    sh4_fschg();

    /* fmov.s fr6,@-r6 ; fmov.s fr4,@-r6 ; fmov.s fr2,@-r6 (pairs) */
    r6 = r6 - 8u;
    wrf32(r6, fr6v);
    wrf32(r6 + 4u, fr7v);
    r6 = r6 - 8u;
    wrf32(r6, fr4v);
    wrf32(r6 + 4u, fr5v);
    r6 = r6 - 8u;
    wrf32(r6, fr2v);
    wrf32(r6 + 4u, fr3v);

    /* fschg : FPSCR.SZ = 0 */
    sh4_fschg();

    /* fmov.s fr1,@-r6 ; mov.l r0,@-r6 (r0 = 0xe0000000) */
    r6 = r6 - 4u;
    wrf32(r6, fr1v);
    r6 = r6 - 4u;
    wr32(r6, 0xe0000000u);
}
