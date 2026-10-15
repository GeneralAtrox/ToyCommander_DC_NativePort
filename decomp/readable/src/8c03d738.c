#include "game.h"

/* Selects the next weapon slot of the viewport's unit that has a weapon. Slot 0 is the main weapon and is
 * skipped; the cycle runs 1..3. Selecting a slot other than 1 clears the viewport's target lock. */
void Player_CycleWeapon(s32 index)
{
    Viewport *viewport = &g_viewports[index];
    Entity *entity = VIEWPORT_ENTITY(viewport);
    UnitExt *unit = entity->ext.unit;
    s32 previous;

    if (unit->weapon == -1) {
        return;
    }
    previous = unit->weapon;

    for (;;) {
        if (unit->weapon >= WEAPON_SLOT_COUNT - 1) {
            unit->weapon = 1;
        } else {
            unit->weapon++;
        }
        if (unit->slots[unit->weapon].enabled != NULL) {
            break;
        }
    }

    if (unit->weapon != previous) {
        Entity_PlaySoundAt(entity, 0x40000003u, &entity->body->xform.pos);
    }
    if (unit->weapon != 1) {
        viewport->lock = 0;
    }
}
