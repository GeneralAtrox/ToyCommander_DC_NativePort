#include "game.h"

/* Stores the wheel contacts and the body contacts of a unit in its kind data. */
void Unit_UpdateContacts(Entity *e)
{
    UnitExt *unit = ENTITY_UNIT(e);

    unit->beam_mask = Unit_GetWheelContacts(e);
    unit->body_contacts = Unit_GetBodyContacts(e);
}
