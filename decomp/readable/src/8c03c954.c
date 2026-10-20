#include "game.h"

/* Scales the pitch input by the body's pitch scale and stores it as the pitch torque (value_148). */
void Body_SetK11Pitch(UnitBodyK11 *body, f32 pitch)
{
    f32 pitch_torque = pitch * body->pitch_scale;

    *(f32 *)((u8 *)body + 0x148) = pitch_torque;
}
