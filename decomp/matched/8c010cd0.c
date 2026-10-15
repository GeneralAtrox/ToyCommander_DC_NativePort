#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {{0}};
    a.r[0] = r4;
    return tc_call(target, &a);
}

static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {{0}};
    a.r[0] = r4;
    a.r[1] = r5;
    return tc_call(target, &a);
}

static u32 call_tail(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0}};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(0x8c041cfe, &a);
}

u32 fn_8c010cd0(s32 param_1, u32 param_2, s32 param_3)
{
    u32 p3 = (u32)param_3;
    u32 r12;
    u32 ok;

    if ((rd32(p3 + 0x64) & 2) != 0) {
        return 0;
    }

    ok = call_r4(0x8c03b8ba, p3);
    if (ok != 0 && param_1 >= 1 && param_1 <= 5) {
        return 0;
    }

    r12 = rd32(p3 + 0x108);

    if (param_1 == 1) {
        if (call_r4(0x8c010a58, p3) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000a, r12 + 0x24);
        return 1;
    }
    if (param_1 == 2) {
        if (call_r4(0x8c010a86, p3) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000b, r12 + 0x24);
        return 1;
    }
    if (param_1 == 3) {
        if (call_r4_r5(0x8c010ae8, p3, param_2) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000d, r12 + 0x24);
        return 1;
    }
    if (param_1 == 4) {
        if (call_r4_r5(0x8c010b38, p3, param_2) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000d, r12 + 0x24);
        return 1;
    }
    if (param_1 == 5) {
        if (call_r4_r5(0x8c010b74, p3, param_2) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000d, r12 + 0x24);
        return 1;
    }
    if (param_1 == 6) {
        if (call_r4_r5(0x8c010c76, p3, param_2) == 0) {
            return 0;
        }
        call_tail(p3, 0x4000000c, r12 + 0x24);
        return 1;
    }
    if (param_1 == 7) {
        if (call_r4(0x8c010bb0, p3) == 0) {
            return 0;
        }
        call_tail(p3, 0x40000009, r12 + 0x24);
        return 1;
    }
    if (param_1 == 8) {
        if (call_r4(0x8c010c4c, p3) == 0) {
            return 0;
        }
        call_tail(p3, 0x40000009, r12 + 0x24);
        return 1;
    }
    return 0;
}
