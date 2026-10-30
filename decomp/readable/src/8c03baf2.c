#include "game.h"

/* Leaves the argument registers r5..r7 holding the values the caller reads after Unit_LoadItem returns. */
static void Unit_LoadItem_SetArgRegs(u32 arg_a, u32 arg_b, u32 arg_c)
{
    sh4_set_r(5, arg_a);
    sh4_set_r(6, arg_b);
    sh4_set_r(7, arg_c);
}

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
    u32 stack_arg = sh4_r(7);
    u32 last_a = (u32)(uintptr_t)carrierBody;
    u32 last_b = (u32)(uintptr_t)unit->def;
    s32 i;

    if (itemCount >= slotCount) {
        if (icons->fail_sound > 0) {
            last_a = (u32)icons->fail_sound;
            last_b = (u32)(uintptr_t)&carrierBody->xform.pos;
            Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
            Entity_PlaySoundAt(carrier, icons->fail_sound, &carrierBody->xform.pos);
            Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
            return;
        }
        Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
        return;
    }

    for (i = 0; i < slotCount; i++) {
        if (slots->items[i] == NULL) {
            RigidBody *itemBody = item->body;
            EntityExtBase *itemExt = item->ext.base;

            if (icons->load_sound > 0) {
                last_a = (u32)icons->load_sound;
                last_b = (u32)(uintptr_t)&carrierBody->xform.pos;
                Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
                Entity_PlaySoundAt(carrier, icons->load_sound, &carrierBody->xform.pos);
                Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
            }
            ENTITY_EXT_IN_SLOT(itemExt) = 1u;
            Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
            RigidBody_Sleep(itemBody);
            Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
            slots->items[i] = item;
            slots->unknown_1c = slots->unknown_1c + 1u;
            slots->selected = i;
            return;
        }
    }
    Unit_LoadItem_SetArgRegs(last_a, last_b, stack_arg);
}
