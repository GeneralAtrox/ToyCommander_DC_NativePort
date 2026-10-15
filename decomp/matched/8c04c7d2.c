#include "tc_rt.h"

u32 fn_8c04c7d2(void)
{
    /* 8c04c7d2: bra 0x8c04c7c6 ; _mov #-0x1,r5  -> tail call with r5 = -1.
     * r4, r6, r7 and fr4-fr11 are not set by this code; they carry the caller's
     * values, which this void function cannot read, so they are passed as zero. */
    TcArgs args = { { 0u, 0xffffffffu, 0u, 0u }, { 0.0f } };

    return tc_call(0x8c04c7c6u, &args);
}
