#include "tc_rt.h"

void fn_8c08e608(s32 param_1, u32 param_r4)
{
    u32 r0;
    u32 r1;
    u32 r6;
    TcArgs args = {0};

    /* sts.l PR,@-r15 is not reproducible here: PR is not visible to C code. */

    r6 = 22050u; /* mov.w 0x8c08e6b6,r6 */
    /* bt/s delay slot: always executed */
    r0 = rd32(param_r4 + 4u);
    if (param_1 != 0) {
        r6 = rd32((u32)param_1 + 4u);
        r6 = rd32(r6 + 0x30u);
    }
    r1 = r6;
    /* jsr delay slot: executed before the call */
    r0 = rd32(r0 + 8u);

    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    args.r[2] = r6;
    args.rlo[0] = r0;
    args.rlo[1] = r1;
    args.rlo[2] = 0u;
    args.rlo[3] = 0x8c067c64u;
    (void)tc_call(0x8c067c64u, &args);

    /* lds.l @r15+,PR and rts: nothing to do here. */
}
