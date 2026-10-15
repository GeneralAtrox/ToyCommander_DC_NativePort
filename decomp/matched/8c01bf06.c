#include "tc_rt.h"

f32 fn_8c01bf06(u32 param_r4)
{
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 first;
    u32 second;
    u32 result;

    first = tc_call(0x8c01ca2c, &args);

    args.r[0] = param_r4;
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = first;
    args.r[1] = second;
    result = tc_call(0x8c0268a8, &args);

    return rdf32(result);
}
