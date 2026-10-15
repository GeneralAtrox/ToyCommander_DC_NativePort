#include "game.h"

/* Sets the turn rate of a kind 10 unit's treads: the steering input scaled by the spin radius. */
void Body_SetK10Turn(UnitBodyK10 *body, f32 steer)
{
    f32 turn_rate = steer * BODY_SPIN_RADIUS(body);

    BODY_TURN_RATE(body) = turn_rate;
}
