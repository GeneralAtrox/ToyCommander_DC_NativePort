#include "tc_rt.h"

u32 fn_8c08d3ac(void)
{
    TcArgs args = {0};
    u32 r3;

    r3 = rd32(0x8c0df1f4u);
    if (r3 == 0u) {
        /* jmp @r1 to 0x8c08d3e2 (tail call, no argument registers) */
        return tc_call(0x8c08d3e2u, &args);
    }
    /* rts with r0 = 4 (mov #4,r0 in the delay slot) */
    return 4u;
}
