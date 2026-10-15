#include "tc_rt.h"

u32 fn_8c0217f8(s32 param_1)
{
    TcArgs args = {{0}};
    u32 r;

    /* cmp/pl r13 ; bf -> return 0 when param_1 <= 0 */
    if (!(param_1 > 0)) {
        return 0;
    }
    /* cmp/ge r2,r13 with r2 = 8 ; bt -> return 0 when param_1 >= 8 */
    if (param_1 >= 8) {
        return 0;
    }
    /* jsr @r1 with r4 = param_1, r5 = 7 */
    args.r[0] = (u32)param_1;
    args.r[1] = 7;
    r = tc_call(0x8c029f4eu, &args);
    /* cmp/gt r3,r0 with r3 = 1 (signed) ; bf -> return 0 */
    if ((s32)r > 1) {
        return 1;
    }
    return 0;
}
