#include "tc_rt.h"

s32 fn_8c026954(u32 param_1, u32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 r13;

    switch (param_1) {
    case 1:
        r13 = 0x4;
        break;
    case 2:
    case 4:
        r13 = 0x30;
        break;
    case 3:
        r13 = 0x100;
        break;
    case 5:
    case 6:
        r13 = 0x54;
        break;
    case 7:
    case 8:
    case 9:
        r13 = 0x118;
        break;
    case 10:
        r13 = 0x144;
        break;
    case 11:
        r13 = 0x14c;
        break;
    case 12:
        r13 = 0x140;
        break;
    default:
        r13 = 0;
        break;
    }

    args.r[0] = param_r4;
    args.r[1] = r13;
    args.r[2] = 0x118;
    args.r[3] = 0x54;
    (void)tc_call(0x8c04eed8, &args);

    return (s32)r13;
}
