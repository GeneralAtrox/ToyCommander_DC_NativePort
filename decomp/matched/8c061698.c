#include "tc_rt.h"

void fn_8c061698(u32 param_r4, u32 param_r0)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r15 = 0x8cffe000;

    /* sts PR,r2; mov.l 0x8c0616ac,r1 (= 0x8c06163e); fmov.s fr13/fr14/fr15,@-r15; lds r1,PR */
    r15 -= 4;
    wrf32(r15, sh4_fr(13));
    r15 -= 4;
    wrf32(r15, sh4_fr(14));
    r15 -= 4;
    wrf32(r15, sh4_fr(15));

    /* jmp @r0 with delay slot frchg: frchg runs before the jump, then the callee returns to 0x8c06163e */
    sh4_frchg();
    args.r[0] = param_r4;
    args.s[0] = rd32(r15);
    args.s[1] = rd32(r15 + 4);
    args.s[2] = rd32(r15 + 8);
    args.s[3] = rd32(r15 + 12);
    args.s[4] = rd32(r15 + 16);
    args.s[5] = rd32(r15 + 20);
    args.s[6] = rd32(r15 + 24);
    args.s[7] = rd32(r15 + 28);
    (void)tc_call(param_r0, &args);

    /* shared tail at 0x8c06163e (code of this function): ftrv xmtrx on fv0, fv4, fv8, fv12 */
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();
    sh4_set_fr(15, rdf32(r15));
    r15 += 4;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4;
    /* jmp @r2 with delay slot fmov.s @r15+,fr12: the load runs, then the function returns */
    sh4_set_fr(12, rdf32(r15));
    r15 += 4;
}
