#include "tc_rt.h"

void fn_8c063fd8(void)
{
    /* Tail call: jmp @r3 to 0x8c04eed8 with r4 = 0x8c0fd680, r5 = 0x34.
     * The callee's r0 becomes this function's result, but the function is void. */
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = 0x8c0fd680u;
    args.r[1] = 0x34u;
    (void)tc_call(0x8c04eed8u, &args);
}
