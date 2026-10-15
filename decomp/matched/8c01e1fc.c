#include "tc_rt.h"

u32 fn_8c01e1fc(u32 param_1)
{
    /* r15 after mov.l r13,@-r15; sts.l PR,@-r15; add #-0x10,r15 */
    u32 frame = 0x8cffe000u - 0x18u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };
    u32 r1;
    u32 r2;
    u32 rf2;
    f32 s3;
    f32 s4;

    args.r[0] = param_1;
    r1 = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x0u, r1);
    r2 = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x4u, r2);
    s3 = tc_callf(0x8c01c0e8u, &args);
    wrf32(frame + 0x8u, s3);
    rf2 = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0xcu, rf2);
    s4 = tc_callf(0x8c01c0e8u, &args);

    args.r[0] = r1;
    args.r[1] = r2;
    args.r[2] = rf2;
    args.fr[0] = s3;
    args.fr[1] = s4;
    (void)tc_call(0x8c020be0u, &args);
    return 0u;
}
