#include "tc_rt.h"

u32 fn_8c04f65a(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };
    u32 a_val;
    u32 b_val;
    u16 c_val;
    u32 v;
    u32 byte2;
    u32 byte3;

    a_val = rd32(0x8c0fc100u);
    b_val = rd32(0x8c0a76c4u);
    if (b_val > a_val + 1000u) {
        wr32(0x8c0fc100u, b_val);
        args.r[0] = b_val;
        args.r[1] = 0x8c0fc100u;
        tc_call(0x8c0b427cu, &args);
        args.r[0] = 0x8c0fc0f4u;
        args.r[1] = 0x8c0fc100u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c0b42a6u, &args);
    }

    c_val = rd16(0x8c0fc0f4u);
    if (c_val >= 2000u) {
        v = (u32)c_val - 2000u;
    } else {
        v = (u32)c_val - 1900u;
    }

    byte2 = (u32)rd8(0x8c0fc0f6u);
    byte3 = (u32)rd8(0x8c0fc0f7u);

    args.r[0] = param_1;
    args.r[1] = 0x8c0fc100u;
    args.r[2] = 0u;
    args.r[3] = v;
    /* Stack words at the call: @(0)=format, @(4)=byte2, @(8)=byte3, @(12)=v, @(16)=param_1.
       @(20) and @(24) hold the saved PR and r13 of the caller, which this C code cannot observe. */
    args.s[0] = 0x8c0a0524u;
    args.s[1] = byte2;
    args.s[2] = byte3;
    args.s[3] = v;
    args.s[4] = param_1;
    tc_call(0x8c06829cu, &args);

    return param_1;
}
