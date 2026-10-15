#include "tc_rt.h"

/* fadd FRm,FRn with FPSCR.SZ=0: FRn = FRn + FRm */
static void fadd_fr(int n, int m)
{
    sh4_set_fr(n, sh4_fr(n) + sh4_fr(m));
}

/* fmov.s @Rm+,FRn with FPSCR.SZ=1: FRn and FRn+1 from addr and addr+4, returns addr+8 */
static u32 fmov_load_pair(u32 addr, int n)
{
    sh4_set_fr(n, rdf32(addr));
    sh4_set_fr(n + 1, rdf32(addr + 4));
    return addr + 8;
}

void fn_8c061714(void)
{
    u32 r0;

    /* fmov.s fr12..fr15,@-r15 (SZ=0 at entry), r15 ends at 0x8cffdff0 */
    wrf32(0x8cffdffc, sh4_fr(12));
    wrf32(0x8cffdff8, sh4_fr(13));
    wrf32(0x8cffdff4, sh4_fr(14));
    wrf32(0x8cffdff0, sh4_fr(15));

    r0 = rd32(0x8c0a84b0);

    sh4_fschg();
    r0 = fmov_load_pair(r0, 14);
    r0 = fmov_load_pair(r0, 12);
    r0 = fmov_load_pair(r0, 10);
    r0 = fmov_load_pair(r0, 8);

    /* fmov fr15,fr6 / fr13,fr4 / fr11,fr2 / fr9,fr0: odd source names are xf (SZ=1) */
    sh4_set_fr(6, sh4_xf(14));
    sh4_set_fr(7, sh4_xf(15));
    sh4_set_fr(4, sh4_xf(12));
    sh4_set_fr(5, sh4_xf(13));
    sh4_set_fr(2, sh4_xf(10));
    sh4_set_fr(3, sh4_xf(11));
    sh4_set_fr(0, sh4_xf(8));
    sh4_set_fr(1, sh4_xf(9));

    sh4_fschg();
    fadd_fr(8, 0);
    fadd_fr(9, 1);
    fadd_fr(10, 2);
    fadd_fr(11, 3);
    fadd_fr(12, 4);
    fadd_fr(13, 5);
    fadd_fr(14, 6);
    fadd_fr(15, 7);

    sh4_fschg();
    sh4_frchg();
    r0 = fmov_load_pair(r0, 14);
    r0 = fmov_load_pair(r0, 12);
    r0 = fmov_load_pair(r0, 10);
    r0 = fmov_load_pair(r0, 8);

    sh4_fschg();
    fadd_fr(15, 7);
    wr32(0x8c0a84b0, r0);
    fadd_fr(14, 6);
    /* fmov.s @r15+,fr15 / fr14 / fr13 / fr12 (SZ=0), restoring the entry values */
    sh4_set_fr(15, rdf32(0x8cffdff0));
    fadd_fr(13, 5);
    fadd_fr(12, 4);
    sh4_set_fr(14, rdf32(0x8cffdff4));
    fadd_fr(11, 3);
    fadd_fr(10, 2);
    sh4_set_fr(13, rdf32(0x8cffdff8));
    fadd_fr(9, 1);
    fadd_fr(8, 0);
    sh4_set_fr(12, rdf32(0x8cffdffc));

    /* fmov fr14,fr7 / fr12,fr5 / fr10,fr3 / fr8,fr1 (SZ=1): odd destination names are xf */
    sh4_fschg();
    sh4_set_xf(6, sh4_fr(14));
    sh4_set_xf(7, sh4_fr(15));
    sh4_set_xf(4, sh4_fr(12));
    sh4_set_xf(5, sh4_fr(13));
    sh4_set_xf(2, sh4_fr(10));
    sh4_set_xf(3, sh4_fr(11));
    sh4_set_xf(0, sh4_fr(8));
    sh4_set_xf(1, sh4_fr(9));

    /* rts, delay slot fschg */
    sh4_fschg();
}
