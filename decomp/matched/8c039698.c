#include "tc_rt.h"

f32 fn_8c039698(u32 param_r4, s32 param_r5)
{
    u32 r4;
    u32 off;

    /* tst r4,r4 / bt; r5 >= 1 and r5 <= 3 (signed); tst 0x2000 against *r4 */
    if (param_r4 != 0 && param_r5 >= 1 && param_r5 <= 3 &&
        (rd32(param_r4) & 0x2000u) != 0) {
        r4 = rd32(param_r4 + 0x44);
        off = ((u32)(param_r5 - 1)) << 2;
        return rdf32(r4 + off);
    }
    return rdf32(0x8c03976c);
}
