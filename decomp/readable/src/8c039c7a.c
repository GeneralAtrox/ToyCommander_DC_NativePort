#include "game.h"

/* Plays the unit's action sound (take-off or landing) at the unit's body, when its UnitDef has one. */
void Unit_PlayActionSound(Entity *e)
{
    UnitDef *def;
    const s32 *action_sound;

    def = e->ext.unit->def;
    if (def == NULL) {
        return;
    }

    /* 0x8: UnitDef flag UNIT_DEF_HAS_ACTION_SOUND (s14.h, not declared in the headers here) */
    if ((def->flags & 0x8u) == 0) {
        return;
    }

    action_sound = def->action_sound;
    if (*action_sound <= 0) {
        return;
    }

    Entity_PlaySoundAt(e, *action_sound, &e->body->xform.pos);
}
