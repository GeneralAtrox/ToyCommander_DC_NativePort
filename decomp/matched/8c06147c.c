#include "tc_rt.h"

void fn_8c06147c(void)
{
    sh4_fschg();
    /* fmov fr15,fr14: SZ=1 pair copy, odd source names xf14,xf15 */
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));
    /* fmov fr13,fr12: odd source names xf12,xf13 */
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    /* rts with delay slot frchg */
    sh4_frchg();
}
