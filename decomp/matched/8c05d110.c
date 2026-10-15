#include "tc_rt.h"

u32 fn_8c05d110(s32 param_r4)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 param = (u32)param_r4;
    u32 sp = 0x8cffe000u;
    u32 frame = sp - 44u;
    u32 p = rd32(param + 0x34u);
    u32 r13 = rd32(param + 0x48u);
    u32 r12 = p + rd32(p + 0x1cu);
    u32 r11 = 1u;
    u32 r8;
    u32 r9;
    u32 cnt;

    wr32(frame + 0x0cu, p + rd32(p + 0x24u));
    wr32(frame + 0x08u, p + rd32(p + 0x2cu));
    wr32(frame + 0x04u, rd32(0x8c0fc390u));
    wr32(frame + 0x00u, rd32(0x8c0fc394u));

    a.r[0] = 0x8c0fd58cu;
    tc_callf(0x8c061498u, &a);
    a.r[0] = param + 0x24u;
    tc_callf(0x8c061becu, &a);

    cnt = rd32(p + 0x18u) - 1u;
    if (cnt != 0u) {
        tc_call(0x8c061500u, &a);
        r8 = 1u;
    } else {
        r8 = 0u;
    }

    for (;;) {
        a.r[0] = r13;
        tc_call(0x8c06167cu, &a);
        a.r[0] = frame;
        a.r[1] = frame + 0x08u;
        a.r[2] = rd32(r12 + 0x18u);
        tc_call(0x8c062268u, &a);
        r9 = rd32(r12 + 0x14u);
        a.fr[0] = rdf32(r13 + 0x30u);
        tc_call(0x8c061af8u, &a);
        a.r[0] = frame + 0x04u;
        a.r[1] = frame + 0x0cu;
        a.r[2] = r9;
        r11 &= tc_call(0x8c062174u, &a);
        if (cnt == 0u) {
            break;
        }
        cnt -= 1u;
        tc_call(0x8c061540u, &a);
        r13 += 0x34u;
        r12 += 0x24u;
    }

    if (r8 != 0u) {
        tc_call(0x8c061520u, &a);
    }
    return r11;
}
