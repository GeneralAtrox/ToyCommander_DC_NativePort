#include "tc_rt.h"

s32 fn_8c077098(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r7;
    u32 r6;
    u32 r2;

    r7 = rd32(r4 + 0x4);
    if ((s32)r7 <= 0) {
        /* bf/s taken: the delay slot still runs */
        r6 = rd32(r4 + 0x20);
        return 0;
    }
    r6 = rd32(r4 + 0x20);

    for (;;) {
        /* LAB_8c0770a0 */
        r2 = rd32(r6 + 0x1c);
        if (r2 == r5) {
            /* LAB_8c0770a6: rts, r0 = r6 */
            return (s32)r6;
        }
        /* LAB_8c0770aa */
        r7 = r7 - 1;
        /* delay slot add #0x54,r6 executes before the branch */
        r6 = r6 + 0x54;
        if ((s32)r7 <= 0) {
            break;
        }
    }
    /* LAB_8c0770b2 */
    return 0;
}
