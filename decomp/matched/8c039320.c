#include "tc_rt.h"

void fn_8c039320(u32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 frame = 0x8cffdfb8u;
    u32 buf = frame + 0x28u;
    u32 obj;
    u32 flag_addr;
    u32 r2;
    u32 r3;

    wr32(frame, param_2);
    obj = rd32(param_1 + 0x34u);
    if (obj != 0u) {
        if ((rd8(param_1 + 0x30u) & 1u) == 0u) {
            wr32(buf, rd32(param_1 + 0x24u));
            wr32(buf + 0x4u, rd32(param_1 + 0x28u));
            wr32(buf + 0x8u, rd32(param_1 + 0x2cu));
        } else {
            args.r[0] = param_1;
            (void)tc_call(0x8c061498u, &args);
            args.r[0] = rd32(param_1 + 0x34u) + 0xcu;
            (void)tc_callf(0x8c061c58u, &args);
            args.r[0] = buf;
            (void)tc_call(0x8c061488u, &args);
        }
    }

    r2 = rd32(param_1);
    r3 = rd32(param_1 + 0x4u);
    wr32(frame + 0x4u, r2);
    wr32(frame + 0x8u, r3);
    r2 = rd32(param_1 + 0x8u);
    r3 = rd32(param_1 + 0xcu);
    wr32(frame + 0xcu, r2);
    wr32(frame + 0x10u, r3);
    r2 = rd32(param_1 + 0x10u);
    r3 = rd32(param_1 + 0x14u);
    wr32(frame + 0x14u, r2);
    wr32(frame + 0x18u, r3);
    r2 = rd32(param_1 + 0x18u);
    r3 = rd32(param_1 + 0x1cu);
    wr32(frame + 0x1cu, r2);
    wr32(frame + 0x20u, r3);
    r2 = rd32(param_1 + 0x20u);
    wr32(frame + 0x24u, r2);

    flag_addr = rd32(obj + 0x4u) + obj;
    if (rd8(flag_addr) == 0u) {
        args.r[0] = param_2;
        args.r[1] = frame + 0x4u;
        args.r[2] = flag_addr;
        (void)tc_call(0x8c039178u, &args);
    } else {
        args.r[0] = param_2;
        args.r[1] = frame + 0x4u;
        args.r[2] = flag_addr;
        (void)tc_call(0x8c03923eu, &args);
    }
}
