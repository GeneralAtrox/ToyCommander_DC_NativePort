#include "game.h"

/* Clears the first count emitter slots of beams and returns the slot just past the last one. */
FxEmitter **UnitSlots_InitBeams(FxEmitter **beams, s32 count)
{
    FxEmitter **slot = beams;
    s32 i;

    for (i = 0; i < count; i++) {
        *slot = NULL;
        slot++;
    }
    return slot;
}
