#include "tc_rt.h"

void fn_8c0230b4(void)
{
    /* jmp @r3 to 0x8c049cd6 (tail call); no argument registers are compared. */
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    (void)tc_call(0x8c049cd6u, &args);
}
