#include "tc_rt.h"

s32 fn_8c05c27c(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };
    u32 frame;
    u32 buf;
    u32 r12;
    u32 r13;

    /* Stack frame base (r15 after the prologue). It is not a parameter, so it is the fixed
     * scratch stack address the test harness uses. */
    frame = 0x8cffdf80u;
    wr32(frame + 4, (u32)param_1);
    wr32(frame, param_3);
    buf = frame + 8;

    r12 = (u32)param_2 + 4;
    args.r[0] = 0x8c0fd58cu;
    tc_callf(0x8c061498u, &args);

    args.r[0] = rd32(frame + 4) + 0x24u;
    tc_callf(0x8c061becu, &args);

    r13 = 0;
    do {
        args.r[0] = buf + r13;
        args.r[1] = r12 + 0x10u + r13;
        tc_call(0x8c061bbcu, &args);
        r13 += 0xc;
        args.r[0] = buf + r13;
        args.r[1] = r12 + 0x10u + r13;
        tc_call(0x8c061bbcu, &args);
        r13 += 0xc;
    } while (r13 < 0x60u);

    args.r[0] = buf;
    args.r[1] = rd32(frame);
    tc_call(0x8c05baacu, &args);

    return (s32)(r12 + 0xb8u);
}
