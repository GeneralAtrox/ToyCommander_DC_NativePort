#include "game.h"

/* Animates the tread texture scroll and the spin of the wheels for one unit. */
void Unit_AnimateTreadsAndWheels(Entity *e, f32 step)
{
    Unit_AnimateTreads(e, step);
    Unit_SpinWheels(e);
}
