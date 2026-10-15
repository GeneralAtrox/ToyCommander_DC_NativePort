#include "game.h"

/* Returns the nearest list A entity whose body lies in the unit's view cone and within the unit's range, or NULL. */
Entity *Unit_FindTargetInView(Entity *unit)
{
    GameWorld *world;
    UnitDef *def;
    HudSlotIcons *icons;
    Transform unit_xf;
    Transform aim_xf;
    Entity *best;
    Entity *e;
    EntityExtA *ext;
    RigidBody *body;
    Vec3 offset;
    f32 range;
    f32 best_dist_sq;
    f32 dist_sq;
    s32 kind;
    s32 in_cone;

    world = g_world;
    if (world->list_a_count == 0) {
        return NULL;
    }

    def = unit->ext.unit->def;
    if (def == NULL) {
        return NULL;
    }

    unit_xf = unit->body->xform;
    kind = unit->desc->kind;

    /* Kinds 11 and 12 also test the cone from a copy of the unit's transform turned a quarter turn about X. */
    aim_xf = unit_xf;
    if (kind == ENTITY_KIND_UNIT_K11 || kind == ENTITY_KIND_UNIT_K12) {
        Mat3_SetRotX(&aim_xf.rot, 0x4000);
    }

    icons = def->slot_icons;
    range = *(f32 *)&icons->unknown_04;
    best_dist_sq = range * range;
    best = NULL;

    for (e = world->list_a; e != NULL; e = e->ext.a->next) {
        ext = e->ext.a;
        if ((e->state_flags & ENTITY_STATE_HALTED) != 0) {
            continue;
        }
        if (ext->value_114 == 0) {
            continue;
        }
        if (*(u32 *)ext->unknown_118 != 0) {
            continue;
        }

        body = e->body;
        offset.x = body->xform.pos.x - unit_xf.pos.x;
        offset.y = body->xform.pos.y - unit_xf.pos.y;
        offset.z = body->xform.pos.z - unit_xf.pos.z;
        dist_sq = Vec3_LengthSq(&offset);
        if (best_dist_sq > dist_sq) {
            in_cone = Transform_InViewCone(&unit_xf, &body->xform.pos, 0x2aaa);
            if (in_cone != 0) {
                best_dist_sq = dist_sq;
                best = e;
            } else if (kind == ENTITY_KIND_UNIT_K11 || kind == ENTITY_KIND_UNIT_K12) {
                in_cone = Transform_InViewCone(&aim_xf, &body->xform.pos, 0x3333);
                if (in_cone != 0) {
                    best_dist_sq = dist_sq;
                    best = e;
                }
            }
        }
    }

    return best;
}
