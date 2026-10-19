#include "game.h"

/* Registers two tagged entries ("TM2X" and "TORQ") for the same handler, then runs fn_8c09ea20. */
u32 fn_8c09c5e6(void)
{
    u32 handler = (u32)(uintptr_t)fn_8c09c4c6;

    fn_8c06df20(handler, 0x58324d54, 7);
    fn_8c06df20(handler, 0x51524f54, 7);
    fn_8c09ea20();
    return 0;
}
