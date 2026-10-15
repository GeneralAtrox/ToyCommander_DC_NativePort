#include "game.h"

/* Draws a pickup's body, unless its kind 6 deadline has been set. */
void Entity_DrawPickup(Entity *e)
{
    UnitExt *unit;

    unit = e->ext.unit;
    if (unit->kind6_deadline != 0) {
        return;
    }
    Entity_DrawBody(e);
}
