#include "tc_rt.h"

u32 fn_8c073c30(u32 param_1, s32 param_2, s32 param_3)
{
    u32 r4 = param_1;
    s32 r5 = 0;
    u8 r3;

    /* cmp/ge r5,r6 : if r6 >= r5, return 0 */
    if (param_3 >= param_2) {
        return 0;
    }
    /* cmp/pl r6 : if r6 <= 0, skip the scan and return r4 */
    if (param_3 <= 0) {
        return r4;
    }
    do {
        /* skip one NUL-terminated string, including its terminator */
        do {
            r3 = rd8(r4);
            r4 = r4 + 1;
        } while (r3 != 0);
        r5 = r5 + 1;
    } while (r5 < param_3);

    return r4;
}
