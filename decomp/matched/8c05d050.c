#include "tc_rt.h"

u32 fn_8c05d050(s32 param_r4)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 p;
    u32 base;
    u32 frame;
    u32 t;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;

    /* frame = r15 after the prologue (r15 - 0x30). */
    frame = 0x8cffdfd0u;
    p = (u32)param_r4;
    r11 = 1u;

    base = rd32(p + 0x34u);
    t = rd32(base + 0x24u) + base;
    r12 = rd32(base + 0x1cu) + base;
    r13 = rd32(p + 0x48u);
    wr32(frame + 0x10u, t);

    base = rd32(p + 0x34u);
    wr32(frame + 0x0cu, rd32(base + 0x2cu) + base);
    wr32(frame + 0x08u, rd32(0x8c0fc38cu));
    wr32(frame + 0x04u, rd32(0x8c0fc390u));
    wr32(frame + 0x00u, rd32(0x8c0fc394u));

    a.r[0] = 0x8c0fd58cu;
    (void)tc_callf(0x8c061498u, &a);

    a.r[0] = p + 0x24u;
    (void)tc_callf(0x8c061becu, &a);

    r10 = rd32(rd32(p + 0x34u) + 0x18u) - 1u;
    if (r10 == 0u) {
        r8 = 0u;
    } else {
        (void)tc_callf(0x8c061500u, &a);
        r8 = 1u;
    }

    for (;;) {
        a.r[0] = r13;
        (void)tc_callf(0x8c06167cu, &a);

        a.r[0] = frame;
        a.r[1] = frame + 0x0cu;
        a.r[2] = rd32(r12 + 0x18u);
        (void)tc_call(0x8c062268u, &a);

        r9 = rd32(r12 + 0x14u);
        a.fr[0] = rdf32(r13 + 0x30u);
        (void)tc_callf(0x8c061af8u, &a);

        a.r[0] = frame + 0x04u;
        a.r[1] = frame + 0x08u;
        a.r[2] = frame + 0x10u;
        a.r[3] = r9;
        r11 &= tc_call(0x8c062050u, &a);

        if (r10 == 0u) {
            break;
        }
        r10 -= 1u;
        (void)tc_callf(0x8c061540u, &a);
        r13 += 0x34u;
        r12 += 0x24u;
    }

    if (r8 != 0u) {
        (void)tc_callf(0x8c061520u, &a);
    }
    return r11;
}
