#include "tc_rt.h"

void fn_8c065c82(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* jmp @r3 with r3 = 0x8c0640ac: tail call, no argument registers set */
    (void)tc_call(0x8c0640acu, &args);
}
