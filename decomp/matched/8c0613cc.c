#include "tc_rt.h"

void fn_8c0613cc(u32 param_r4)
{
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11; (void)fr12; (void)fr13; (void)fr14; (void)fr15;
    /* 8c0613cc  frchg */
    sh4_frchg();
    /* 8c0613ce  fmov.s @r4+,fr10 */
    fr10 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613d0  fldi0 fr14 */
    fr14 = 0.0f;
    /* 8c0613d2  fmov.s @r4+,fr6 */
    fr6 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613d4  fldi0 fr13 */
    fr13 = 0.0f;
    /* 8c0613d6  fmov.s @r4+,fr2 */
    fr2 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613d8  fldi0 fr12 */
    fr12 = 0.0f;
    /* 8c0613da  fmov.s @r4+,fr9 */
    fr9 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613dc  fldi0 fr11 */
    fr11 = 0.0f;
    /* 8c0613de  fmov.s @r4+,fr5 */
    fr5 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613e0  fldi0 fr7 */
    fr7 = 0.0f;
    /* 8c0613e2  fmov.s @r4+,fr1 */
    fr1 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613e4  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c0613e6  fmov.s @r4+,fr8 */
    fr8 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613e8  fldi1 fr15 */
    fr15 = 1.0f;
    /* 8c0613ea  fmov.s @r4+,fr4 */
    fr4 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0613ec  fmov.s @r4,fr0 */
    fr0 = rdf32(param_r4);
    /* 8c0613ee  rts; 8c0613f0  frchg */
    sh4_set_r(4, param_r4); sh4_set_fr(0, fr0); sh4_set_fr(1, fr1); sh4_set_fr(2, fr2); sh4_set_fr(3, fr3); sh4_set_fr(4, fr4); sh4_set_fr(5, fr5); sh4_set_fr(6, fr6); sh4_set_fr(7, fr7); sh4_set_fr(8, fr8); sh4_set_fr(9, fr9); sh4_set_fr(10, fr10); sh4_set_fr(11, fr11); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    sh4_frchg();
    return;
}
