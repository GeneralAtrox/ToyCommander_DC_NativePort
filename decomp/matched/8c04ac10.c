#include "tc_rt.h"

void fn_8c04ac10(void)
{
    /* bra 0x8c04ae34 (delay slot nop): tail call, no argument registers set here */
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c04ae34u, &args);
}
