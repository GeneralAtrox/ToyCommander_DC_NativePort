#include "tc_rt.h"

u32 fn_8c04ac6a(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4)
{
    TcArgs args;
    u32 r0;
    u32 r12;
    u32 r13;

    /* 8c04ac7a..8c04ac7e: r4..r7 and fr4 are saved to the frame; jsr 0x8c04a860 takes no register arguments */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    r0 = tc_call(0x8c04a860u, &args);
    if (r0 == 0xffffffffu) {
        return 0xffffffffu;
    }
    r12 = r0;

    /* 8c04ac8c..8c04ac8e: bsr 0x8c04ac3c with r4 = r12, r5 = saved r4 */
    args.r[0] = r12;
    args.r[1] = param_r4;
    args.r[2] = 0;
    args.r[3] = 0;
    r13 = tc_call(0x8c04ac3cu, &args);

    /* 8c04ac94..8c04ac9a: bsr 0x8c04ad6c with fr4 = saved fr4, r4 = r13 */
    args.r[0] = r13;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_callf(0x8c04ad6cu, &args);

    /* 8c04ac9c..8c04aca0: bsr 0x8c04adca with r4 = r13, r5 = saved r6 */
    args.r[0] = r13;
    args.r[1] = param_r6;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c04adcau, &args);

    /* 8c04aca2..8c04aca6: bsr 0x8c04ad94 with r4 = r13, r5 = saved r5 */
    args.r[0] = r13;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c04ad94u, &args);

    /* 8c04aca8..8c04acb0: jsr 0x8c04a7ec with r4 = r12, r5 = 0, r6 = saved r7 */
    args.r[0] = r12;
    args.r[1] = 0;
    args.r[2] = param_r7;
    args.r[3] = 0;
    (void)tc_call(0x8c04a7ecu, &args);

    /* 8c04acb2: return value is r13 */
    return r13;
}
