#include "tc_rt.h"

u32 fn_8c067d18(u32 param_r0, u32 param_r1)
{
    u32 r0 = param_r0;
    u32 r1 = param_r1;

    if (r0 == 0) {
        wr32(0x8c1129f4, 0x0000044e);
        return 0;
    }
    /* div0u; mov #0,r2; 32x (rotcl r1; div1 r0,r2): unsigned r1 / r0,
       the high word is zero so the quotient always fits in r1 */
    r1 = r1 / r0;
    return r1;
}
