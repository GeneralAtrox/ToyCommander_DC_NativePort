#include "tc_rt.h"

s32 fn_8c09c3fc(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 macl;
    u32 r3;

    r0 = (u32)param_2;              /* mov r5,r0 */
    r0 = r0 + 1u;                   /* add #0x1,r0 */
    macl = (u32)param_1 * r0;       /* mul.l r4,r0 (low 32 bits) */
    r0 = macl;                      /* sts MACL,r0 */
    r0 = r0 << 1;                   /* shll r0 */
    r0 = r0 + 0x1fu;                /* add #0x1f,r0 */
    r3 = 0xffffffe0u;               /* mov #-0x20,r3 */
    r0 = r0 & r3;                   /* and r3,r0 */
    r0 = r0 + 0x40u;                /* rts; _add #0x40,r0 */
    return (s32)r0;
}
