#include "game.h"

/* Forgets the entities and projectile that last hit e: clears its target, last hit projectile, attacker and
 * shooter in the kind data. */
void Entity_ClearHitRefs(Entity *e)
{
    EntityExtBase *ext = e->ext.base;

    ext->target = NULL;
    ext->last_projectile = NULL;
    ext->attacker = NULL;
    ext->shot_by = NULL;
}
