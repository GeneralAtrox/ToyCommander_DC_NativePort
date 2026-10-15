#include "game.h"

/* Sets the kind 11 pitch torque: the stick pitch scaled by the body's pitch scale. */
void Body_SetK11Pitch(UnitBodyK11 *body, f32 pitch)
{
    f32 pitch_scale = BODY_K11_PITCH_SCALE(body);

    *(f32 *)((u8 *)body + 0x148) = pitch * pitch_scale;
}
