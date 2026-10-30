#include "tc_rt.h"

void fn_8c0614c0(u32 param_r4)
{
    u32 r0 = 0, r4 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    (void)r0; (void)r4; (void)fr0; (void)fr1; (void)fr2; (void)fr3;
    /* 8c0614c0  sts pr,r5 */
    /* 8c0614c2  bsr 0x8c0613f4; 8c0614c4  fldi1 fr3 */
    fr3 = 1.0f;
    sh4_set_fr(3, fr3);
    a.r[0] = r4;
    r0 = tc_call(0x8c0613f4u, &a);
    r4 = sh4_r(4); fr3 = sh4_fr(3);
    /* 8c0614c6  fmov.s @r4+,fr2 */
    fr2 = rdf32(r4);
    r4 += 4u;
    /* 8c0614c8  fneg fr2 */
    fr2 = -fr2;
    /* 8c0614ca  fmov.s @r4+,fr1 */
    fr1 = rdf32(r4);
    r4 += 4u;
    /* 8c0614cc  fneg fr1 */
    fr1 = -fr1;
    /* 8c0614ce  fmov.s @r4,fr0 */
    /* 8c0614d0  fneg fr0 */
    fr0 = -rdf32(r4);
    /* 8c0614d2  ftrv xmtrx,fv0 */
    { f32 v_[4]; v_[0] = fr0; v_[1] = fr1; v_[2] = fr2; v_[3] = fr3; sh4_ftrv(v_); fr0 = v_[0]; fr1 = v_[1]; fr2 = v_[2]; fr3 = v_[3]; }
    /* 8c0614d4  fschg */
    sh4_fschg();
    /* 8c0614d6  fmov dr0,xd12 */
    sh4_set_xf(12, fr0);
    sh4_set_xf(13, fr1);
    /* 8c0614d8  fmov dr2,xd14 */
    sh4_set_xf(14, fr2);
    sh4_set_xf(15, fr3);
    /* 8c0614da  jmp @r5; 8c0614dc  fschg */
    sh4_fschg();
    sh4_set_r(4, r4); sh4_set_fr(0, fr0); sh4_set_fr(1, fr1); sh4_set_fr(2, fr2); sh4_set_fr(3, fr3);
    return;
}
