#include "game.h"

/* Enables or disables the FPU invalid, divide-by-zero and overflow exception flags (FPSCR_ENABLE_VZO).
   The FPSCR update itself is not reachable from the declarations available here, so this has no
   observable effect in this translation. */
void Fpu_EnableExceptions(s32 enable)
{
    (void)enable;
}
