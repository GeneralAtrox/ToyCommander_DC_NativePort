#include "tc_rt.h"

/* Byte-wise string compare, the loop at 0x8c067f4c in asm.txt.
 * Each byte is loaded sign-extended (mov.b), and the result is the
 * difference of the first pair that is a terminating 0 or that differs. */
static s32 cmp_bytes(u32 p1, u32 p2)
{
    s32 a;
    s32 b;

    for (;;) {
        a = (s32)(s8)rd8(p1);
        b = (s32)(s8)rd8(p2);
        p1 += 1;
        p2 += 1;
        if (a == 0 || a != b) {
            return a - b;
        }
    }
}

s32 fn_8c067ed8(u32 param_1, u32 param_2)
{
    TcArgs args = {{0}, {0}};

    /* asm.txt: when (param_1 | param_2) & 3 != 0 the original branches to the
     * byte loop at 0x8c067f4c. */
    if (((param_1 | param_2) & 3) != 0) {
        return cmp_bytes(param_1, param_2);
    }

    /* Aligned path (falls through from 0x8c067ede; not in asm.txt).
     * The original calls 0x8c067ee0 and returns its r0. */
    args.r[0] = param_1;
    args.r[1] = param_2;
    return (s32)tc_call(0x8c067ee0, &args);
}
