#include "tc_rt.h"

s32 fn_8c02309a(s32 param_1, s32 param_2)
{
    u32 r0;

    r0 = (u32)param_1;              /* mov r4,r0 */
    r0 = r0 + 0xFFFFFFFFu;          /* add #-0x1,r0 */
    r0 = r0 << 2;                   /* shll2 r0 */
    r0 = r0 << 1;                   /* shll r0 */
    r0 = r0 + (u32)param_2;         /* add r5,r0 */
    r0 = r0 + 0x63u;                /* rts; _add #0x63,r0 (delay slot) */
    return (s32)r0;
}
