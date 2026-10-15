#include "tc_rt.h"

u32 fn_8c01cbc6(f32 param_fr4, u32 param_r4)
{
    TcArgs args = {0};
    f32 fr0;
    f32 fr3;

    /* sts.l PR,@-r15 stores the caller's PR at 0x8cffdffc. PR is not visible to C,
     * and lds.l restores it from that slot, so the slot is left alone here. */
    /* add #-0x4,r15: r15 = 0x8cffdff8 from here on. */
    /* _fmov.s fr4,@r15 (delay slot of bsr) */
    wrf32(0x8cffdff8, param_fr4);

    /* bsr 0x8c01c0e8 with r4 = param_r4, fr4 = param_fr4, and r15 = 0x8cffdff8 */
    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    args.s[0] = rd32(0x8cffdff8);
    args.s[1] = rd32(0x8cffdffc);
    args.s[2] = rd32(0x8cffe000);
    args.s[3] = rd32(0x8cffe004);
    args.s[4] = rd32(0x8cffe008);
    args.s[5] = rd32(0x8cffe00c);
    args.s[6] = rd32(0x8cffe010);
    args.s[7] = rd32(0x8cffe014);
    fr0 = tc_callf(0x8c01c0e8, &args);

    /* fmov.s @r15,fr3 */
    fr3 = rdf32(0x8cffdff8);
    /* fmov fr0,fr4; fcmp/gt fr4,fr3: T = (fr3 > fr4) */
    /* add #0x4,r15; lds.l @r15+,PR; _movt r0: r0 = T */
    return (fr3 > fr0) ? 1u : 0u;
}
