#include "tc_rt.h"

void fn_8c056a0a(u32 param_1)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 frame = 0x8cffdfd8u;
    u32 buf = frame + 4u;

    wr32(frame, param_1);

    tc_call(0x8c057ac0u, &args);
    tc_call(0x8c06c090u, &args);

    args.r[0] = buf;
    tc_call(0x8c06bd98u, &args);

    args.r[0] = rd32(frame);
    args.r[1] = buf;
    tc_call(0x8c06d028u, &args);
}
