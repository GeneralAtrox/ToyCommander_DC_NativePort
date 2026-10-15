#include "tc_rt.h"

void fn_8c0615e0(u32 param_1, u32 param_2, u32 param_r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 sp = 0x8cffe000u;

    u32 target;

    args.r[0] = param_2;
    args.r[1] = param_1;
    args.r[2] = param_2;
    target = tc_call(0x8c061498u, &args);

    /* fmov.s fr12..fr15,@-r15 */
    wrf32(sp - 4u, sh4_fr(12));
    wrf32(sp - 8u, sh4_fr(13));
    wrf32(sp - 12u, sh4_fr(14));
    wrf32(sp - 16u, sh4_fr(15));

    sh4_frchg();

    /* jsr @r0: r0 still holds the first callee's return value */
    args.r[0] = param_1;
    (void)tc_call(target, &args);

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);

    /* frchg sits in the delay slot of jsr @r1: it runs before the call */
    args.r[0] = param_r4;
    sh4_frchg();
    (void)tc_call(0x8c0614e0u, &args);

    /* fmov.s @r15+,fr15 .. fr12 */
    sh4_set_fr(15, rdf32(sp - 16u));
    sh4_set_fr(14, rdf32(sp - 12u));
    sh4_set_fr(13, rdf32(sp - 8u));
    sh4_set_fr(12, rdf32(sp - 4u));

    /* jmp @r2 returns to the caller (saved PR) */
}
