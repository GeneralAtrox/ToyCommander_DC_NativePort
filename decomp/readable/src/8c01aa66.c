#include "game.h"

/* Scales the stick pitch by the body's pitch scale and stores it in the body's pitch word. */
void Body_SetK12Pitch(UnitBodyK12 *body, f32 pitch)
{
    u8 *bytes = (u8 *)body;
    f32 scale = *(f32 *)(bytes + 0x124);

    *(f32 *)(bytes + 0x13c) = pitch * scale;
}
