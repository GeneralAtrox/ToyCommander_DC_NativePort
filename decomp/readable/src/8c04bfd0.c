#include "game.h"

/* Stub for the PVR busy wait: it does no work and reports a fixed status value. */
u32 Pvr_BusyStub1(void)
{
    return 0x78;
}
