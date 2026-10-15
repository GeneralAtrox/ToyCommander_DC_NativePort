#include "game.h"

/* Forgets the beam emitter of a projectile that has one (PROJECTILE_BEAM). */
void Projectile_ClearBeam(Projectile *p)
{
    if ((p->flags & PROJECTILE_BEAM) != 0) {
        p->beam = NULL;
    }
}
