#include "tc_rt.h"

void fn_8c05d1c6(s32 param_r4)
{
    TcArgs args;
    u32 self = (u32)param_r4;
    u32 frame = 0x8cffe000u - 0x2cu; /* r15 after the prologue (caller stack base 0x8cffe000) */
    u32 obj = rd32(self + 0x34u);
    u32 rec24 = rd32(obj + 0x1cu) + obj;
    u32 rec34 = rd32(self + 0x48u);
    u32 count;
    u32 flag;
    u32 v14;

    wr32(frame + 0xcu, rd32(obj + 0x24u) + obj);
    wr32(frame + 0x8u, rd32(obj + 0x2cu) + obj);
    wr32(frame + 0x4u, rd32(0x8c0fc38cu));
    wr32(frame + 0x0u, rd32(0x8c0fc394u));

    args.r[0] = 0x8c0fd58cu;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    tc_callf(0x8c061498u, &args);

    args.r[0] = self + 0x24u;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    tc_callf(0x8c061becu, &args);

    count = rd32(obj + 0x18u) - 1u;
    flag = (count != 0u) ? 1u : 0u;
    if (count != 0u) {
        args.r[0] = 0u;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c061500u, &args);
    }

    for (;;) {
        args.r[0] = rec34;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c06167cu, &args);

        args.r[0] = frame;
        args.r[1] = frame + 0x8u;
        args.r[2] = rd32(rec24 + 0x18u);
        args.r[3] = 0u;
        tc_call(0x8c062268u, &args);

        v14 = rd32(rec24 + 0x14u);
        args.r[0] = frame;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        args.fr[0] = rdf32(rec34 + 0x30u);
        tc_call(0x8c061af8u, &args);

        args.r[0] = frame + 0x4u;
        args.r[1] = frame + 0xcu;
        args.r[2] = v14;
        args.r[3] = 0u;
        tc_call(0x8c06225cu, &args);

        if (count == 0u) {
            break;
        }
        count = count - 1u;
        args.r[0] = 0u;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c061540u, &args);
        rec34 = rec34 + 0x34u;
        rec24 = rec24 + 0x24u;
    }

    if (flag != 0u) {
        args.r[0] = 0u;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c061520u, &args);
    }
}
