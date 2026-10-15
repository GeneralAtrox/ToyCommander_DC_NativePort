#include "tc_rt.h"

u32 fn_8c01da6e(u32 param_2)
{
    TcArgs a = {0};
    u32 r0_1;
    f32 f_1;
    f32 f_2;
    f32 f_3;

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-0xc,r15  (r15 becomes 0x8cffdfec) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, 0u);

    /* jsr 0x8c01ca2c (r4 = param_2); mov.l r0,@r15 */
    a.r[0] = param_2;
    r0_1 = tc_call(0x8c01ca2cu, &a);
    wr32(0x8cffdfecu, r0_1);

    /* jsr 0x8c01c0e8 (r4 = param_2); fmov fr0,@(4,r15) */
    a.r[0] = param_2;
    f_1 = tc_callf(0x8c01c0e8u, &a);
    wrf32(0x8cffdff0u, f_1);

    /* jsr 0x8c01c0e8 (r4 = param_2); fmov fr0,@(8,r15) */
    a.r[0] = param_2;
    f_2 = tc_callf(0x8c01c0e8u, &a);
    wrf32(0x8cffdff4u, f_2);

    /* jsr 0x8c01c0e8 (r4 = param_2); result stays in fr0 and is copied to fr6 */
    a.r[0] = param_2;
    f_3 = tc_callf(0x8c01c0e8u, &a);

    /* jsr 0x8c02036e (r4 = [r15], fr4 = [r15+4], fr5 = [r15+8], fr6 = fr0) */
    a.r[0] = rd32(0x8cffdfecu);
    a.fr[0] = rdf32(0x8cffdff0u);
    a.fr[1] = rdf32(0x8cffdff4u);
    a.fr[2] = f_3;
    (void)tc_call(0x8c02036eu, &a);

    /* mov #0,r0 ; add #0xc,r15 ; lds.l @r15+,PR ; mov.l @r15+,r13 ; rts */
    return 0u;
}
