#include "game.h"

/* Sets how the viewport shows the entity it follows, by the entity's kind. Kinds 11 and 12 start their
 * aim node (the roll or tilt node of the unit) before the mode is set. */
void Viewport_SetFollowMode(Viewport *vp, Entity *ent)
{
    s32 kind = ent->desc->kind;
    UnitExt *unit;

    if (kind == ENTITY_KIND_UNIT_K10) {
        vp->follow_mode = VIEW_FOLLOW_KIND10;
    } else if (kind == ENTITY_KIND_UNIT_K11) {
        unit = ENTITY_UNIT(ent);
        AimNode_Start(UNIT_ROLL_NODE(unit), 0, 0, 0);
        vp->follow_mode = VIEW_FOLLOW_KIND11;
    } else if (kind == ENTITY_KIND_UNIT_K12) {
        unit = ENTITY_UNIT(ent);
        AimNode_Start(UNIT_TILT_NODE(unit), 0, 0, 0);
        vp->follow_mode = VIEW_FOLLOW_KIND12;
    }
}
