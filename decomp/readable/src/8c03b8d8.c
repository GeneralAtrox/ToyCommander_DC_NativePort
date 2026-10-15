#include "game.h"

/* The first word of a unit definition's static pose animation, or 0 when the unit has no static pose. */
s32 Unit_GetStaticPoseAnim(const Entity *e)
{
    const UnitDef *def;
    const s32 *anim;

    def = e->ext.unit->def;
    if (def == NULL) {
        return 0;
    }
    if ((def->flags & UNIT_DEF_STATIC_POSE) == 0) {
        return 0;
    }
    anim = UNIT_DEF_STATIC_POSE_ANIM(def);
    return *anim;
}
