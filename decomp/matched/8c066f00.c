#include "tc_rt.h"

void fn_8c066f00(void)
{
    TcArgs args = {0};
    u32 r0;

    do {
        r0 = tc_call(0x8c0b0866, &args);
    } while (r0 != 0);
}
