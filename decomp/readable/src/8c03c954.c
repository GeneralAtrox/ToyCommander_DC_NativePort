#include "game.h"

/* Sets the kind 11 pitch torque: value_148 = pitch scaled by the body's pitch_scale. */
void Body_SetK11Pitch(UnitBodyK11 *body, f32 pitch)
{
    body->value_148 = pitch * body->pitch_scale;
}
