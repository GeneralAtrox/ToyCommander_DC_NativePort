#include "tc_rt.h"

void fn_8c04c00c(u32 param_1)
{
    TcArgs args = { { 8, param_1, 0x8c10fde8, 0 }, { 0 } };

    /* jmp @r3 with the delay slot restoring r15: tail call to 8c06bd24 */
    tc_call(0x8c06bd24, &args);
    return;
}
