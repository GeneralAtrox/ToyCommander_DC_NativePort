#include "tc_rt.h"

void fn_8c0635b8(u32 param_1)
{
    /* add #0x8,r4 */
    u32 r4 = param_1 + 8;

    /* fmov.s fr12,@r4 */
    wrf32(r4, sh4_fr(12));

    /* fmov.s fr13,@-r4 */
    r4 = r4 - 4;
    wrf32(r4, sh4_fr(13));

    /* rts; delay slot: fmov.s fr14,@-r4 */
    r4 = r4 - 4;
    wrf32(r4, sh4_fr(14));
}
