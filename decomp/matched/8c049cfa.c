#include "tc_rt.h"

void fn_8c049cfa(void)
{
    /* sts.l PR,@-r15 / lds.l @r15+,PR around the bsr: tc_rt.h gives no access to PR or r15,
     * so the PR save slot on the stack is not reproduced. */
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c049cd6u, &args);
    wr32(0x8c0d904cu, 0);
}
