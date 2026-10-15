#include "tc_rt.h"

/* fschg sets FPSCR.SZ=1, so the fmov.s @r0+ opcodes are 8-byte transfers into a DR pair.
 * DRn = FRn (even, word at addr) : FRn+1 (odd, word at addr+4). */
static void fmov_dr_load(u32 addr, int dr)
{
    sh4_set_xf(dr, rdf32(addr));
    sh4_set_xf(dr + 1, rdf32(addr + 4u));
}

s32 fn_8c061540(void)
{
    u32 r0 = rd32(0x8c0a84b0u);

    fmov_dr_load(r0, 14);
    fmov_dr_load(r0 + 8u, 12);
    fmov_dr_load(r0 + 16u, 10);
    fmov_dr_load(r0 + 24u, 8);
    fmov_dr_load(r0 + 32u, 6);
    fmov_dr_load(r0 + 40u, 4);
    fmov_dr_load(r0 + 48u, 2);
    fmov_dr_load(r0 + 56u, 0);

    /* r0 was post-incremented by each of the 8 transfers (8 bytes each). */
    return (s32)(r0 + 64u);
}
