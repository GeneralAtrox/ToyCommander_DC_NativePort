#include "game.h"

/* Stub for the PVR busy check: always reports the same constant (0x78). */
u32 Pvr_BusyStub2(void)
{
    return 0x78u;
}
