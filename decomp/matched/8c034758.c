#include "tc_rt.h"

void fn_8c034758(s32 param_2)
{
    TcArgs args = {0};
    u32 base = (u32)param_2;
    u32 r3;
    u32 i;

    /* mov.w 0x8c03480a,r0 (= 0x88); mov.l @(r0,r5),r3 */
    r3 = rd32(base + 0x88u);

    /* add #-4,r15; mov.l r3,@r15: r15 is 0x8cffe000 at entry, so the store is at 0x8cffdffc.
     * The delay slot (add #4,r15) restores r15 before the bra, so the call sees r15 = 0x8cffe000. */
    wr32(0x8cffdffcu, r3);

    /* mov #0,r6; mov r3,r4; bra 0x8c0345f8 */
    args.r[0] = r3;
    args.r[1] = base;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    (void)tc_call(0x8c0345f8u, &args);
}
