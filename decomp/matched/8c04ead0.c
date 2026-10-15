#include "tc_rt.h"

s32 fn_8c04ead0(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r8_entry;
    u32 ret;
    u32 r11;
    u32 r12;
    u32 spill;

    r8_entry = sh4_r(8);
    if (rd32(0x8c0dfa38) != 0) {
        args.r[0] = param_1;
        return (s32)tc_call(0x8c04e55a, &args);
    }

    args.r[0] = param_1;
    ret = tc_call(0x8c04d07a, &args);
    args.r[0] = ret;
    wr32(0x8c0fc0bc, ret);
    sh4_set_r(8, 0x8c06829c);
    if (ret == 0) {
        wr32(0x8c0dfb50, 2);
        args.r[0] = 0x8c0dfb54;
        args.s[0] = 0x8c0a035c;
        args.s[1] = param_1;
        tc_call(0x8c06829c, &args);
        sh4_set_r(8, r8_entry);
        return 0;
    }

    r11 = tc_call(0x8c04f0cc, &args);
    if (r11 == 0) {
        wr32(0x8c0dfb50, 1);
        args.r[0] = 0x8c0dfb54;
        args.s[0] = 0x8c0a039c;
        args.s[1] = param_1;
        tc_call(0x8c06829c, &args);
        wr32(0x8c0fc0bc, 0);
        sh4_set_r(8, r8_entry);
        return 0;
    }

    args.r[0] = param_1;
    args.r[1] = 0;
    r12 = tc_call(0x8c04cf18, &args);
    if (r12 == 0) {
        wr32(0x8c0dfb50, 2);
        args.r[0] = 0x8c0dfb54;
        args.s[0] = 0x8c0a035c;
        args.s[1] = param_1;
        tc_call(0x8c06829c, &args);
        args.r[0] = r11;
        tc_call(0x8c04f102, &args);
        wr32(0x8c0fc0bc, 0);
        sh4_set_r(8, r8_entry);
        return 0;
    }

    args.r[0] = r12;
    args.r[1] = r11;
    args.r[2] = rd32(0x8c0fc0bc);
    spill = tc_call(0x8c04cfac, &args);
    if (rd32(0x8c0a7588) != 0) {
        args.r[0] = r12;
        tc_call(0x8c04e50e, &args);
        wr32(0x8c0a7588, 0);
    } else if (rd32(0x8c0a758c) != 0) {
        args.r[0] = r12;
        tc_call(0x8c04d9de, &args);
    } else {
        args.r[0] = r12;
        tc_call(0x8c04f854, &args);
    }

    if (spill == rd32(0x8c0fc0bc)) {
        sh4_set_r(8, r8_entry);
        return (s32)r11;
    }
    wr32(0x8c0dfb50, 7);
    args.r[0] = 0x8c0dfb54;
    args.s[0] = 0x8c0a0410;
    args.s[1] = param_1;
    tc_call(0x8c06829c, &args);
    args.r[0] = r11;
    tc_call(0x8c04f102, &args);
    wr32(0x8c0fc0bc, 0);
    sh4_set_r(8, r8_entry);
    return 0;
}
