#include "game.h"

/* Draws a world object's mesh when it is inside the view frustum and not hidden by an occluder. */
void WorldObject_Draw(WorldObject *obj)
{
    MeshNode *node = WORLD_OBJECT_NODE(obj);
    Vec3 *corners = (Vec3 *)obj->unknown_060;

    MeshNode_GetBoundCorners(node, corners);
    if (MeshNode_CullToFrustum(node) == 0) {
        return;
    }
    if (Occluders_BoxVisible(corners) == 0) {
        return;
    }

    Light_SetList(NULL);
    Lights_AddWorldLights();
    Lights_AddInGridRange(&obj->grid);
    MeshNode_Draw(node, 2);
}
