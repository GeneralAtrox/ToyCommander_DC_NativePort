#include "tc_rt.h"

u32 fn_8c044156(s32 param_1)
{
    /* r13 = param_1 (the object pointer). sp is r15 after "add #-0x18,r15": the 0x18-byte
     * stack buffer that the callees receive in r4. */
    u32 r13 = (u32)param_1;
    u32 sp = 0x8cffdfe0u;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r0;
    u32 target;

    /* bsr 0x8c0437cc with r4 = sp, r5 = param_1 */
    args.r[0] = sp;
    args.r[1] = r13;
    r0 = tc_call(0x8c0437cc, &args);

    if (r0 == 0) {
        /* mov #-1,r3; mov.l r3,@(8,r13) */
        wr32(r13 + 0x8, 0xffffffffu);
        return 0;
    }

    /* mov.l @(0x54,r13),r2; jsr @r2 with r4 = sp, r5 = param_1 */
    target = rd32(r13 + 0x54);
    args.r[0] = sp;
    args.r[1] = r13;
    (void)tc_call(target, &args);

    /* bsr 0x8c044114 with r4 = param_1 */
    args.r[0] = r13;
    (void)tc_call(0x8c044114, &args);

    return 1;
}
