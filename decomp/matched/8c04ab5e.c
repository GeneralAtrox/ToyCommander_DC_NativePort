#include "tc_rt.h"

void fn_8c04ab5e(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    args.r[0] = 0x8c0a7328u;
    (void)tc_call(0x8c06ea9au, &args);
    wr32(0x8c0a734cu, 0u);
}
