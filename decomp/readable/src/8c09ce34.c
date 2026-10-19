#include "game.h"

/* Toggles the FPU transfer size mode (FPSCR.SZ, single/pair moves). */
void fn_8c09ce34(void)
{
    sh4_fschg();
}
