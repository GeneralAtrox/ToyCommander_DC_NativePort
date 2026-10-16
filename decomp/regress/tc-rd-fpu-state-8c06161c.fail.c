/* BROKEN CONTROL: fv8 is not transformed, so fr8..fr11 differ at the last call (the whole FPU is compared there). */
#include "tc_rt.h"

void fn_8c06161c(u32 param_1, u32 param_2, u32 param_r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r15;

    /* 8c06161c: r0 = 0x8c0613cc, r1 = 0x8c06141c, bra 8c0615e4 */
    r0 = 0x8c0613cc;
    r1 = 0x8c06141c;

    /* shared tail 8c0615e4 */
    r3 = param_r4;
    args.r[0] = param_2; /* delay slot: mov r6,r4 */
    args.r[1] = param_1;
    args.r[2] = param_2;
    r0 = tc_call(r0, &args); /* jsr @r0 */

    r15 = 0x8cffe000;
    r15 -= 4;
    wrf32(r15, sh4_fr(12)); /* fmov.s fr12,@-r15 */
    r15 -= 4;
    wrf32(r15, sh4_fr(13));
    r15 -= 4;
    wrf32(r15, sh4_fr(14));
    r15 -= 4;
    wrf32(r15, sh4_fr(15));

    sh4_frchg();
    args.r[0] = param_1; /* delay slot: mov r5,r4 */
    r0 = tc_call(r0, &args); /* jsr @r0 */

    sh4_ftrv_fv(0);
    args.r[0] = r3; /* mov r3,r4 */
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(12);

    sh4_frchg(); /* delay slot of jsr @r1 */
    (void)tc_call(r1, &args); /* jsr @r1 */

    sh4_set_fr(15, rdf32(r15)); /* fmov.s @r15+,fr15 */
    r15 += 4;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4;
    sh4_set_fr(12, rdf32(r15)); /* delay slot of jmp @r2 */
}
