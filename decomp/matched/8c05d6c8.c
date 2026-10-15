#include "tc_rt.h"

u32 fn_8c05d6c8(s32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args;
    u32 sp;
    u32 p;
    u32 i;
    u32 ret;
    f32 f6;
    f32 f5;
    f32 f7;

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-0xc,r15 */
    wr32(0x8cffe000u - 4u, sh4_r(13));
    sp = 0x8cffe000u - 20u;

    /* mov.l r6,@(8,r15) ; mov.l r5,@(4,r15) ; mov.l r3,@r15 */
    wr32(sp + 8u, param_5);
    wr32(sp + 4u, param_4);
    wr32(sp, 0x8c05e9e8u);

    /* jsr @r2 with r4 = param_3, r5 = @(8,r15), r6 = @(4,r15) */
    args.r[0] = (u32)param_3;
    args.r[1] = rd32(sp + 8u);
    args.r[2] = rd32(sp + 4u);
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    ret = tc_call(0x8c05e9e8u, &args);

    /* tst r0,r0 ; bf ... ; bra 0x8c05d70c with r4 = 0 */
    if (ret == 0u) {
        return 0u;
    }

    p = (u32)param_3;

    /* fmov.s @(12,p),fr6 ; fmov.s @(16,p),fr5 ; fmov.s @(20,p),fr7 */
    f6 = rdf32(p + 12u);
    f5 = rdf32(p + 16u);
    f7 = rdf32(p + 20u);

    /* fneg fr6 ; fneg fr5 ; fmov fr7,fr4 ; fneg fr4 */
    f6 = -f6;
    f5 = -f5;
    f7 = -f7;

    /* fmov.s fr4,@r5 ; fmov.s fr5,@-r5 ; fmov.s fr6,@r6 */
    wrf32(p + 20u, f7);
    wrf32(p + 16u, f5);
    wrf32(p + 12u, f6);

    /* mov #0x1,r4 ; mov r4,r0 */
    return 1u;
}
