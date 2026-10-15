#include "game.h"

/* Puts an unloaded item down under its carrier: the item takes the carrier's rotation and is moved to the
 * carrier's bottom. The placement is undone when the item would be too high above the ground, or when it
 * overlaps another body. Returns 1 when the item was placed. */
s32 Unit_PlaceUnloadedItem(Entity *carrier, Entity *item)
{
    RigidBody *carrier_body = carrier->body;
    RigidBody *item_body = item->body;
    Transform saved_xf = item_body->xform;
    Vec3 bottom;
    Vec3 probe_from;
    s32 placeable = 1;

    item_body->xform.rot = carrier_body->xform.rot;

    if (carrier->desc->kind == UNIT_KIND_K10) {
        Shape_GetRearBottom((const ShapeObj *)carrier_body, &bottom);
        Entity_UpdateMesh(item, ENTITY_GRID_PHASE_BEFORE);
        Shape_ApplyBottomOffset((ShapeObj *)item_body, &bottom, &probe_from);
        if (Entity_ProbeDownFrom(item, &probe_from) > 50.0f) {
            placeable = 0;
        }
    } else if (carrier->desc->kind == UNIT_KIND_K11 || carrier->desc->kind == UNIT_KIND_K12) {
        Shape_GetBottom((const ShapeObj *)carrier_body, &bottom);
        Entity_UpdateMesh(item, ENTITY_GRID_PHASE_BEFORE);
        Shape_SetBottom((ShapeObj *)item_body, &bottom);
    }

    if (placeable != 0 && GridNode_Refresh(&item->grid) != 0 && Entity_OverlapsAnyBody(item) == 0) {
        item->event_flags |= ENTITY_EVENT_MOVED;
        if ((item->state_flags & ENTITY_STATE_FLAG_800000) != 0) {
            item->state_flags &= ~ENTITY_STATE_MESH_LIT;
        }
        ShapeVec_AddTo(&item_body->dyn.velocity, &carrier_body->dyn.velocity);
        item_body->flags &= ~RIGID_ASLEEP;
        return 1;
    }

    item_body->xform = saved_xf;
    Entity_UpdateMesh(item, ENTITY_GRID_PHASE_BEFORE);
    GridNode_Refresh(&item->grid);
    return 0;
}
