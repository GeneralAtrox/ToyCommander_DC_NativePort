#include "tc_rt.h"

/* fschg sets FPSCR.SZ=1, so each fmov with a odd FRm field is an XD (back-bank pair) store of 8 bytes. */
static void store_xd(u32 addr, int n)
{
    wrf32(addr, sh4_xf(n));
    wrf32(addr + 4u, sh4_xf(n + 1));
}

void fn_8c061500(void)
{
    u32 r0 = rd32(0x8c0a84b0u);

    r0 -= 8u;
    store_xd(r0, 0);
    r0 -= 8u;
    store_xd(r0, 2);
    r0 -= 8u;
    store_xd(r0, 4);
    r0 -= 8u;
    store_xd(r0, 6);
    r0 -= 8u;
    store_xd(r0, 8);
    r0 -= 8u;
    store_xd(r0, 10);
    r0 -= 8u;
    store_xd(r0, 12);
    r0 -= 8u;
    store_xd(r0, 14);

    wr32(0x8c0a84b0u, r0);
}
