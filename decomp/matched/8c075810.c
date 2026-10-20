#include "tc_rt.h"

void fn_8c075810(s32 param_2, u32 param_3)
{
    u32 p;
    u32 a;
    u32 e;
    u32 q;
    u32 r1;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr11;

    /* add #4,r4 */
    a = (u32)param_2 + 4u;
    /* add #0x40,r14 ; mov r14,r6 */
    e = sh4_r(14) + 0x40u;
    sh4_set_r(14, e);

    /* fmov.s @r5+ loads (SZ=0) */
    p = param_3;
    fr5 = rdf32(p + 0u);
    fr6 = rdf32(p + 4u);
    fr7 = rdf32(p + 8u);
    fr1 = rdf32(p + 12u);
    fr2 = rdf32(p + 16u);
    fr3 = rdf32(p + 20u);
    fr10 = rdf32(p + 24u);
    fr11 = rdf32(p + 28u);
    fr0 = rdf32(p + 32u);

    /* mov.l @r4+,r1 ; fmov.s @r4+,fr8 ; fmov.s @r4,fr9 */
    r1 = rd32(a);
    a = a + 4u;
    fr8 = rdf32(a);
    a = a + 4u;
    fr9 = rdf32(a);

    fr4 = sh4_fr(4);

    /* fschg (SZ=1): fmov moves register pairs */
    sh4_fschg();

    /* fmov.s fr6,@-r6 ; fmov.s fr4,@-r6 ; fmov.s fr2,@-r6 ; fmov.s fr0,@-r6 */
    wrf32(e - 8u, fr6);
    wrf32(e - 4u, fr7);
    wrf32(e - 16u, fr4);
    wrf32(e - 12u, fr5);
    wrf32(e - 24u, fr2);
    wrf32(e - 20u, fr3);
    wrf32(e - 32u, fr0);
    wrf32(e - 28u, fr1);

    /* add #-8,r6 (after pref) ; mov.l 0x8c07584c,r0 = 0xe0000000 */

    /* fmov.s fr10,@-r6 ; fmov.s fr8,@-r6 */
    wrf32(e - 48u, fr10);
    wrf32(e - 44u, fr11);
    wrf32(e - 56u, fr8);
    wrf32(e - 52u, fr9);

    /* fschg (SZ=0) */
    sh4_fschg();

    /* mov.l r1,@-r6 ; mov.l r0,@-r6 */
    wr32(e - 60u, r1);
    wr32(e - 64u, 0xe0000000u);

    /* final pref @r6 (r6 = e-64) sends the block at e-64. Words at e-40 and e-36
       were never stored to, so the store queue still holds them from the block
       sent 0x40 bytes earlier (e-64-0x40): copy them from there. */
    q = e - 64u;
    if (q >= 0xe0000000u && q < 0xe4000000u) {
        wr32(q + 24u, rd32(q - 0x40u + 24u));
        wr32(q + 28u, rd32(q - 0x40u + 28u));
    }

    /* loaded FPU registers keep their new values at exit */
    sh4_set_fr(0, fr0);
    sh4_set_fr(1, fr1);
    sh4_set_fr(2, fr2);
    sh4_set_fr(3, fr3);
    sh4_set_fr(5, fr5);
    sh4_set_fr(6, fr6);
    sh4_set_fr(7, fr7);
    sh4_set_fr(8, fr8);
    sh4_set_fr(9, fr9);
    sh4_set_fr(10, fr10);
    sh4_set_fr(11, fr11);
}
