#include "game.h"

/* Puts item into the carrier's first free HUD slot and puts its body to sleep. The load sound plays on success;
 * when every slot is taken, the fail sound plays instead. */
void Unit_LoadItem(Entity *carrier, Entity *item)
{
    UnitExt *unit = ENTITY_UNIT(carrier);
    HudSlotIcons *icons = unit->def->slot_icons;
    UnitSlots *slots = unit->slots_info;
    RigidBody *carrierBody = carrier->body;
    s32 slotCount = icons->count;
    s32 itemCount = (s32)slots->unknown_1c;
    s32 i;

    if (itemCount >= slotCount) {
        if (icons->fail_sound > 0) {
            Entity_PlaySoundAt(carrier, icons->fail_sound, &carrierBody->xform.pos);
        }
        return;
    }

    for (i = 0; i < slotCount; i++) {
        if (slots->items[i] == NULL) {
            RigidBody *itemBody = item->body;
            EntityExtBase *itemExt = item->ext.base;

            if (icons->load_sound > 0) {
                Entity_PlaySoundAt(carrier, icons->load_sound, &carrierBody->xform.pos);
            }
            /* EntityExtBase has no named field at 0x118 yet: a loaded flag, set to 1 */
            *(u32 *)((u8 *)itemExt + 0x118) = 1u;
            RigidBody_Sleep(itemBody);
            slots->items[i] = item;
            slots->unknown_1c = slots->unknown_1c + 1u;
            slots->selected = i;
            return;
        }
    }
}
