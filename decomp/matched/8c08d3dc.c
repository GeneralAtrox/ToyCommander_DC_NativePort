#include "tc_rt.h"

void fn_8c08d3dc(u32 param_1)
{
    /* mov.l 0x8c08d3fc,r3 (= 0x8c0af80c); rts; _mov.l r4,@r3 */
    wr32(0x8c0af80cu, param_1);
}
