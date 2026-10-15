#include "tc_rt.h"

void fn_8c027bd6(u32 param_r4)
{
    u32 flags;
    TcArgs args = {0};

    /* r4 is overwritten by the global load below before it is read */
    (void)param_r4;

    /* mov.l 0x8c027c30,r3 / mov.l @r3,r4 */
    flags = rd32(0x8c0a4110);

    /* tst #8 / bt, then tst #0x10 / bt: return only when (flags & 8) != 0 and (flags & 0x10) == 0 */
    if ((flags & 0x8) != 0 && (flags & 0x10) == 0) {
        return;
    }

    /* jmp @r3 to 8c031de0 (tail call); r4 still holds the loaded flags, callee takes no arguments */
    args.r[0] = flags;
    tc_call(0x8c031de0, &args);
}
