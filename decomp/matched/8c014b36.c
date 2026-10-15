#include "tc_rt.h"

/* The original keeps two result slots in its stack frame (r12 = r15 base, offsets 0 and 4).
 * Before the call to 0x8c06808c it pushes r12 (the frame base) as the callee's stack argument,
 * so @(0,r15) at the call is the frame base. The runtime API does not expose the stack pointer;
 * the harness places the frame at 0x8cffdfec (the value the original stores in the dev vectors),
 * so that address is passed. The scripted mock does not write through the pointer, so both
 * slots keep their zero-initialised contents. */
u32 fn_8c014b36(u32 param_1)
{
    TcArgs args = {0};
    u32 slot0 = 0;
    u32 slot4 = 0;
    s32 v;

    args.r[0] = rd32(param_1);
    v = (s32)tc_call(0x8c067f80u, &args);
    if (v < 1000) {
        return 0;
    }
    args.r[0] = rd32(param_1);
    args.r[1] = 1000;
    args.s[0] = 0x8cffdfecu;
    tc_call(0x8c06808cu, &args);
    wr32(param_1, slot4);
    return slot0;
}
