#include "tc_rt.h"

u32 fn_8c040e0c(void)
{
    u32 r0;
    u32 r1;
    u32 r2;

    /* 8c040e0c..8c040e12: r0 = *(0x8c0a72fc); if (r0 != 2) goto return_0 */
    r0 = rd32(0x8c0a72fc);
    if (r0 != 0x2) {
        return 0;
    }

    /* 8c040e14..8c040e1e: r2 = *(0x8c0d63c0); r1 = *(0x8c0d63bc);
     * cmp/hi r1,r2 -> T = (unsigned)r2 > (unsigned)r1; bf -> return_0 */
    r2 = rd32(0x8c0d63c0);
    r1 = rd32(0x8c0d63bc);
    if (r2 <= r1) {
        return 0;
    }

    /* 8c040e20: rts; mov #1,r0 */
    return 1;
}
