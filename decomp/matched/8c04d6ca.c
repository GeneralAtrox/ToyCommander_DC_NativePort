#include "tc_rt.h"

void fn_8c04d6ca(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = rd32(0x8c0df828u);
    (void)tc_call(0x8c04d50au, &args);
    wr32(0x8c0df828u, 0u);
    (void)tc_call(0x8c0b305eu, &args);
}
