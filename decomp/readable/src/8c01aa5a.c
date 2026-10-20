#include "game.h"

/* Scales the K12 unit's turn value by its spin inertia and stores it as value_134. */
void Body_SetK12Turn(UnitBodyK12 *body, f32 steer)
{
    body->value_134 = steer * body->spin_inertia;
}
