#include "tc_rt.h"

void fn_8c0611d8(u32 param_r4)
{
    /* The original only updates FPSCR: FPSCR |= 0xe00 when r4 != 0, FPSCR &= ~0xe00 when r4 == 0.
       tc_rt.h has no FPSCR accessor and context.md does not list the FPU as state, so that update
       is not observable here. No memory writes, no calls, no return value. */
    (void)param_r4;
}
