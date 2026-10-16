#include "tc_rt.h"

/* FAIL fixture: r0 names the wrong matrix routine (0x8c061498, the one 8c06167c dispatches to). */
void fn_8c061664(u32 param_r4)
{
    TcArgs args = {0};

    args.r[0] = param_r4;
    args.rlo[0] = 0x8c061498u;
    (void)tc_call(0x8c061630u, &args);
}
