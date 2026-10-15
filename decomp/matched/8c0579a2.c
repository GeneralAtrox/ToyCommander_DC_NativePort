#include "tc_rt.h"

/* Loads the global at global_addr into r4, sets r5 = index, and calls 0x8c0575f4. */
static void call_with_global(u32 global_addr, u32 index)
{
    TcArgs args = {0};
    args.r[0] = rd32(global_addr);
    args.r[1] = index;
    (void)tc_call(0x8c0575f4u, &args);
}

void fn_8c0579a2(void)
{
    call_with_global(0x8c0fce04u, 0u);
    call_with_global(0x8c0fce10u, 1u);
    call_with_global(0x8c0fce08u, 2u);
    call_with_global(0x8c0fce14u, 3u);
    /* bra: tail call to 0x8c0575f4 with r5 = 4 */
    call_with_global(0x8c0fce0cu, 4u);
}
