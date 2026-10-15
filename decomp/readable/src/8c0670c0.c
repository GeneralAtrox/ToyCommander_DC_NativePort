#include "game.h"

/* Registers the VMU done and progress handlers with the BIOS callback slots. */
void Vmu_InstallCallbacks(void)
{
    Bu_SetCallback74((SdkProc)Vmu_OnDone);
    Bu_SetCallback78((SdkProc)Vmu_OnProgress);
}
