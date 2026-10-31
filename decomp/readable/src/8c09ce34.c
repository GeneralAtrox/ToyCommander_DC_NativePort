#include "game.h"

/* Toggles the FPU transfer size mode (FPSCR.SZ, single/pair moves). */
void Fpu_SetTransferSize(void)
{
    sh4_fschg();
}
