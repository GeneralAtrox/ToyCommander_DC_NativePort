#include "tc_rt.h"

void fn_8c011260(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 ptr = p + 0xcc;
    u32 result;
    TcArgs args = {0};

    args.r[0] = ptr;
    args.r[1] = p + 0x60;
    tc_call(0x8c039320, &args);
    args.r[0] = ptr;
    result = tc_call(0x8c060578, &args);
    if (result != 0) {
        args.r[0] = p + 0x60;
        result = tc_call(0x8c038e72, &args);
        if (result != 0) {
            args.r[0] = 0;
            tc_call(0x8c053f54, &args);
            tc_call(0x8c025ca0, &args);
            args.r[0] = p + 4;
            tc_call(0x8c045d54, &args);
            args.r[0] = ptr;
            args.r[1] = 2;
            tc_call(0x8c05d42c, &args);
        }
    }
}
