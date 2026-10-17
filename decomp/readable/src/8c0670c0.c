#include "game.h"

/* Registers the VMU done and progress handlers with the BIOS callback slots. */
void Vmu_InstallCallbacks(void)
{
    buSetCompleteCallback((SdkProc)Vmu_OnDone);
    buSetProgressCallback((SdkProc)Vmu_OnProgress);
}
