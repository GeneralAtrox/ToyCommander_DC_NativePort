#include "game.h"

/* Enables or disables the FPU invalid, divide-by-zero and overflow traps in FPSCR. */
void Fpu_EnableExceptions(s32 enable)
{
    u32 fpscr = sh4_sts_fpscr();

    if (enable != 0) {
        fpscr |= FPSCR_ENABLE_VZO;
    } else {
        fpscr &= ~FPSCR_ENABLE_VZO;
    }
    sh4_lds_fpscr(fpscr);
}
