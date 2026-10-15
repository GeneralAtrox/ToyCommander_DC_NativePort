#include "tc_rt.h"

void fn_8c061488(u32 param_1)
{
    u32 r4;

    r4 = param_1 + 12;                  /* add #0xc,r4 */
    /* frchg: fr12..fr14 now name the original back bank xf12..xf14 */
    r4 = r4 - 4;
    wrf32(r4, sh4_xf(12));              /* fmov.s fr12,@-r4 */
    r4 = r4 - 4;
    wrf32(r4, sh4_xf(13));              /* fmov.s fr13,@-r4 */
    r4 = r4 - 4;
    wrf32(r4, sh4_xf(14));              /* fmov.s fr14,@-r4 */
    /* rts; delay slot frchg swaps the banks back, so the bank state is unchanged */
}
