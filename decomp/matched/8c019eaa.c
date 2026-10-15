#include "tc_rt.h"

void fn_8c019eaa(void)
{
    TcArgs args = {0};
    u32 r1;

    r1 = rd32(0x8c0a76c4u);
    wr32(0x8c0a4124u, r1);
    (void)tc_call(0x8c04f4ecu, &args);
    (void)tc_call(0x8c04bebeu, &args);
    (void)tc_call(0x8c049820u, &args);
    return;
}
