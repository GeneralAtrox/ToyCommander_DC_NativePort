#include "tc_rt.h"

u32 fn_8c01dc0a(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    (void)tc_call(0x8c022716u, &args);
    return 0;
}
