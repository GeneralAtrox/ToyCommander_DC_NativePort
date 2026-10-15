#include "game.h"

/* The first word of the pose animation table of a unit's UnitDef, if the def has the flag 0x20000 set. */
s32 Unit_GetPose90Anim(const Entity *e)
{
    UnitExt *unit;
    const UnitDef *def;
    const s32 *pose_anim;

    unit = ENTITY_UNIT(e);
    def = unit->def;
    if (def == NULL) {
        return 0;
    }
    if ((def->flags & 0x00020000u) == 0) {
        return 0;
    }
    pose_anim = (const s32 *)(uintptr_t)def->unknown_90;
    return *pose_anim;
}
