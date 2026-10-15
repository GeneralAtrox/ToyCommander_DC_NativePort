#include "tc_rt.h"

void fn_8c08ffca(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9)
{
    u32 g = 0x8c0a77a0u;      /* literal-pool global */
    u32 frame = 0x8cffdfe4u;  /* r15 after push r13, push r12, push PR, add #-0x10 (entry r15 0x8cffe000) */
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 ; (sts.l PR,@-r15 not representable: no PR access) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));

    /* fmov fr6,@(8,r15) ; fmov fr7,@(12,r15) ; fmov.s fr8,@r15 ; fmov fr9,@(4,r15) */
    wrf32(frame + 8u, param_fr6);
    wrf32(frame + 0xcu, param_fr7);
    wrf32(frame + 0u, param_fr8);
    wrf32(frame + 4u, param_fr9);

    /* call 1: bsr 0x8c08f196, delay slot fmov.s @r12,fr6 */
    a.r[0] = param_r4;
    a.fr[0] = param_fr4;
    a.fr[1] = param_fr5;
    a.fr[2] = rdf32(g);
    a.fr[3] = param_fr7;
    a.fr[4] = param_fr8;
    a.fr[5] = param_fr9;
    (void)tc_call(0x8c08f196u, &a);

    /* call 2: fmov.s @r12,fr6 ; fmov.s @(12,r15),fr5 ; mov r13,r4 ;
     * bsr 0x8c08f196, delay slot fmov.s @(8,r15),fr4 */
    a.fr[2] = rdf32(g);
    a.fr[1] = rdf32(frame + 0xcu);
    a.r[0] = param_r4;
    a.fr[0] = rdf32(frame + 8u);
    (void)tc_call(0x8c08f196u, &a);

    /* call 3 (tail): fmov.s @r15,fr4 ; fmov.s @(4,r15),fr5 ; mov r13,r4 ;
     * fmov.s @r12,fr6 ; then the pops and bra 0x8c08f1c4 */
    a.fr[0] = rdf32(frame + 0u);
    a.fr[1] = rdf32(frame + 4u);
    a.r[0] = param_r4;
    a.fr[2] = rdf32(g);
    (void)tc_call(0x8c08f1c4u, &a);
}
