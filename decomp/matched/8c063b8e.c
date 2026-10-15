#include "tc_rt.h"

u32 fn_8c063b8e(u32 param_1, u32 param_2)
{
    u32 r6;
    u32 r7;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* mov r5,r6 ; mov r4,r0 */
    r6 = param_2;

    /* fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4;

    /* mov r4,r7 ; add #0x8,r7 */
    r7 = param_1 + 8;

    /* fmov.s @r6+,fr5 */
    fr5 = rdf32(r6);
    r6 += 4;

    /* fneg fr6 */
    fr6 = -fr6;

    /* fmov.s @r6,fr4 */
    fr4 = rdf32(r6);

    /* fneg fr5 ; fneg fr4 */
    fr5 = -fr5;
    fr4 = -fr4;

    /* fmov.s fr4,@r7 ; fmov.s fr5,@-r7 ; fmov.s fr6,@r0 */
    wrf32(r7, fr4);
    r7 -= 4;
    wrf32(r7, fr5);
    wrf32(param_1, fr6);

    /* mov #0xc,r0 ; fmov.s @(r0,r5),fr3 ; fmov fr3,@(r0,r4) */
    fr3 = rdf32(param_2 + 12);
    wrf32(param_1 + 12, fr3);

    /* rts ; mov r4,r0 */
    return param_1;
}
