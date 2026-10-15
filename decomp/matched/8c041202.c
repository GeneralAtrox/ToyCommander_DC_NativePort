#include "tc_rt.h"

static u32 call_int(u32 target, u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs args = { { r4v, r5v, r6v, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &args);
}

u32 fn_8c041202(u32 param_1, s32 param_2, u32 param_3)
{
    u32 elem;
    u32 ret;

    if (param_2 >= (s32)rd32(param_1 + 8)) {
        return 0;
    }

    elem = rd32(rd32(param_1 + 4) + ((u32)param_2 << 2));

    if (rd32(0x8c0a7588u) != 0) {
        ret = call_int(0x8c04e520u, rd32(param_1), elem, 0u);
    } else if (rd32(0x8c0a758cu) != 0) {
        ret = call_int(0x8c04db8cu, rd32(param_1), elem, 0u);
    } else {
        ret = call_int(0x8c04f89cu, rd32(param_1), elem, 0u);
    }

    if (ret == 0) {
        return 0;
    }

    ret = call_int(0x8c04cfacu, rd32(param_1), param_3, 10u);
    if (ret != 10u) {
        return 0;
    }

    return rd32(param_3);
}
