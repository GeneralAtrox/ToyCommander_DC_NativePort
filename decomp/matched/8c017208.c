#include "tc_rt.h"

void fn_8c017208(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 r13;
    u32 r4;
    TcArgs args;

    /* mov r4,r13 ; mov r4,r12 ; sts.l PR (not observable) */
    r13 = p;

    /* jsr 8c04eed8 with r4 = p, r5 = 0x18 */
    args.r[0] = p;
    args.r[1] = 0x18u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c04eed8u, &args);

    /* fmov fr3,@(0x14,r13) with fr3 = 1.0 */
    wrf32(r13 + 0x14u, 1.0f);

    /* r13 += 0x18 ; jsr 8c04eed8 with r4 = p + 0x18, r5 = 0x30 */
    r13 = r13 + 0x18u;
    args.r[0] = p + 0x18u;
    args.r[1] = 0x30u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c04eed8u, &args);

    /* loop: r4 = 2, run until the decremented counter is 0 */
    r4 = 2u;
    do {
        /* fmov fr3,@(0x14,r13) */
        wrf32(r13 + 0x14u, 1.0f);
        r4 = r4 - 2u;
        /* add #0x18,r13 */
        r13 = r13 + 0x18u;
        /* fmov fr3,@(0x14,r13) */
        wrf32(r13 + 0x14u, 1.0f);
        /* bt/s: delay slot add #0x18,r13 */
        r13 = r13 + 0x18u;
    } while (r4 > 0u);
}
