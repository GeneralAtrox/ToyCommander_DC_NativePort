#include "tc_rt.h"

s32 fn_8c01c5c4(u32 param_2)
{
    TcArgs args = {0};
    u32 c1;
    u32 c2;
    u32 c3;
    u32 c4;
    f32 res;

    /* r13 = param_2; each bsr gets r4 = r13 */
    args.r[0] = param_2;

    c1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfe8, c1);

    c2 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfec, c2);

    c3 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, c3);

    c4 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, c4);

    /* FPUL = c4 -> fr3 ; FPUL = c3 -> fr2 ; FPUL = c2 -> fr1 ; FPUL = c1 -> fr0 */
    args.fr[3] = (f32)(s32)c4; /* fr7 = fr3 */
    args.fr[2] = (f32)(s32)c3; /* fr6 = fr2 */
    args.fr[1] = (f32)(s32)c2; /* fr5 = fr1 */
    args.fr[0] = (f32)(s32)c1; /* fr4 = fr0 */

    res = tc_callf(0x8c04f154, &args);

    return sh4_ftrc(res);
}
