#include "game.h"

/* Registers two tagged entries ("TM2X" and "TORQ") for the same handler, then runs Lib_MoviePatchStepOffsets. */
u32 Lib_RegisterLoaders(void)
{
    u32 handler = (u32)(uintptr_t)Obj_SetValue;

    Movie_AudioAcquireSlot(handler, 0x58324d54, 7);
    Movie_AudioAcquireSlot(handler, 0x51524f54, 7);
    Lib_MoviePatchStepOffsets();
    return 0;
}
