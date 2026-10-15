#include "tc_rt.h"

u32 fn_8c05d2c8(s32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    /* entry r15 is 0x8cffe000; the prologue lowers it by 36 (7 pushes + add #-8) */
    u32 sp = 0x8cffdfdcu;
    u32 p = (u32)param_r4;
    u32 a = rd32(p + 0x34);
    u32 r3 = rd32(a + 0x24) + a;
    u32 r12 = rd32(a + 0x1c) + a;
    u32 r13 = rd32(p + 0x48);
    u32 g = rd32(0x8c0fc390u);
    u32 a2;
    u32 r10;
    u32 r9;
    u32 r11 = 1;
    u32 r8;
    u32 r0;

    wr32(sp + 4, r3);
    wr32(sp, g);

    args.r[0] = 0x8c0fd58cu;
    tc_callf(0x8c061498u, &args);
    args.r[0] = p + 0x24;
    tc_callf(0x8c061becu, &args);

    a2 = rd32(p + 0x34);
    r10 = rd32(a2 + 0x18) - 1;
    if (r10 == 0) {
        r9 = 0;
    } else {
        tc_call(0x8c061500u, &args);
        r9 = 1;
    }

    for (;;) {
        args.r[0] = r13;
        tc_call(0x8c06167cu, &args);
        r8 = rd32(r12 + 0x14);
        args.fr[0] = rdf32(r13 + 0x30);
        tc_callf(0x8c061af8u, &args);
        args.r[0] = sp;
        args.r[1] = sp + 4;
        args.r[2] = r8;
        r0 = tc_call(0x8c062174u, &args);
        r11 &= r0;
        if (r10 == 0) {
            break;
        }
        r10 -= 1;
        tc_call(0x8c061540u, &args);
        r13 += 0x34;
        r12 += 0x24;
    }

    if (r9 != 0) {
        tc_call(0x8c061520u, &args);
    }
    return r11;
}
