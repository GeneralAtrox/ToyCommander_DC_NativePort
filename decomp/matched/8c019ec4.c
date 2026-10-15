#include "tc_rt.h"

void fn_8c019ec4(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    (void)tc_call(0x8c04f50c, &args);
    (void)tc_call(0x8c04bf2c, &args);
    return;
}
