#include "tc_rt.h"

void fn_8c08f664(f32 param_1, f32 param_2, u32 param_3, f32 param_fr4, f32 param_fr6, u32 param_r5)
{
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 a;
    f32 d;
    f32 c;
    f32 t8;
    f32 t9;
    u32 r6;
    TcArgs args = {0};

    fr4 = param_fr4;
    fr5 = param_1;
    fr6 = param_fr6;
    fr7 = param_2;

    /* fmov fr6,fr3; fsub fr4,fr3 */
    a = fr6 - fr4;
    /* fmov fr7,fr2; fsub fr5,fr2 */
    d = fr7 - fr5;
    /* mova 0x8c08f764,r0; fmov.s @r0,fr9 */
    c = rdf32(0x8c08f764u);
    /* fmul fr9,fr8 */
    t8 = a * c;
    /* fmul fr9,fr2->fr9 */
    t9 = d * c;
    /* fmov fr4,fr2; fadd fr8,fr2 */
    fr2 = fr4 + t8;
    /* fmov fr5,fr3; fadd fr9,fr3 */
    fr3 = fr5 + t9;

    /* fmov.s fr2,@r15 ; fmov fr3,@(r0,r15) with r15 = 0x8cffdff8 */
    wrf32(0x8cffdff8u, fr2);
    wrf32(0x8cffdffcu, fr3);

    /* mov #0x3c,r6; and r4,r6 */
    r6 = 0x3cu;
    r6 = r6 & param_3;

    if (r6 == 0x4u) {
        fr6 = fr2;
    } else if (r6 == 0x8u) {
        fr4 = fr2;
    } else if (r6 == 0x10u) {
        fr7 = fr3;
    } else {
        fr5 = fr3;
    }

    /* bra 0x8c08f1f2 ; add #8,r15 */
    sh4_set_r(14, sh4_r(14));
    args.r[0] = param_3;
    args.r[1] = param_r5;
    args.r[2] = r6;
    args.r[3] = 0u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    (void)tc_call(0x8c08f1f2u, &args);
}
