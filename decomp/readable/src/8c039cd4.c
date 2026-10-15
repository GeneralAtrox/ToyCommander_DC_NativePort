#include "game.h"

static f32 AbsF32(f32 v)
{
    return (v < 0.0f) ? -v : v;
}

/* Plays a unit's turn sound while it turns hard: the pose mixer's turn weights (weights[2], weights[3]) must
 * exceed the threshold. Nothing plays while the turn sound handle is still running. */
void Unit_UpdateTurnSound(Entity *e)
{
    UnitExt *unit;
    UnitDef *def;
    UnitSlots *slots;
    UnitPoseMix *pose;
    s32 *turn_handle;
    const s32 *turn_sound_id;
    const f32 threshold = 0.84999996f;
    f32 lean;
    s32 handle;
    s32 sound;

    unit = e->ext.unit;
    def = unit->def;
    if (def == NULL) {
        return;
    }
    /* UnitDef.flags 0x10: the unit has a turn sound (UNIT_DEF_SLOT_30) */
    if ((def->flags & 0x10u) == 0) {
        return;
    }
    if (unit->beam_mask == 0) {
        return;
    }

    pose = UNIT_POSE_MIX(e->body);
    lean = AbsF32(pose->weights[2]);
    if (!(lean > threshold)) {
        lean = AbsF32(pose->weights[3]);
        if (!(lean > threshold)) {
            return;
        }
    }

    slots = unit->slots_info;
    turn_handle = slots->turn_sound;
    turn_sound_id = def->turn_sound;
    handle = *turn_handle;
    if (handle != 0) {
        if (Sound_FindVoice(handle) != NULL) {
            return;
        }
    }

    sound = *turn_sound_id;
    if (sound <= 0) {
        return;
    }
    *turn_handle = Entity_PlaySoundAt(e, sound, &e->body->xform.pos);
}
