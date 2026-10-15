#include "game.h"

/* Cell range of a grid node: the node's bounding box (found from its owner, by node type) is clipped to the
 * world grid and converted to cell indices in out. Returns 1 when the range is not empty in x, y and z. */
s32 GridNode_GetCellRange(GridRange *out, const GridNode *node)
{
    Aabb box = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    SpatialGrid *grid = g_world->mem.grid;

    if (node->type == GRID_NODE_ENTITY || node->type == GRID_NODE_ENTITY_3) {
        Entity *entity = (Entity *)node->owner;

        if (entity->desc->kind < GRID_ENTITY_KIND_MIN) {
            return 0;
        }
        MeshNode_ComputeBoundingBox((MeshNode *)entity->body, &box);
    } else if (node->type == GRID_NODE_LIGHT) {
        Entity *entity = (Entity *)node->owner;
        s32 grid_on = entity->ext.base->grid_on;

        if (grid_on == 1 || grid_on == 2 || grid_on == 3) {
            Light *light = (Light *)entity->body;
            f32 radius_sq;
            f32 radius;

            radius_sq = (light->far_sq > light->near_sq) ? light->far_sq : light->near_sq;
            radius = sh4_fsqrt_rm(radius_sq);
            box.min.x = light->xform.pos.x - radius;
            box.min.y = light->xform.pos.y - radius;
            box.min.z = light->xform.pos.z - radius;
            box.max.x = light->xform.pos.x + radius;
            box.max.y = light->xform.pos.y + radius;
            box.max.z = light->xform.pos.z + radius;
        }
    } else if (node->type == GRID_NODE_MESH) {
        MeshNode_ComputeBoundingBox((MeshNode *)node->owner, &box);
    } else if (node->type == WORLD_OBJECT_GRID_TYPE) {
        MeshNode_ComputeBoundingBox(WORLD_OBJECT_NODE((WorldObject *)node->owner), &box);
    } else if (node->type == GRID_NODE_SHAPE) {
        u8 *shape_ref = *(u8 **)((u8 *)node->owner + 0x60);

        Shape_GetBounds((const BodyShape *)(shape_ref + 0x4c), (const Vec3 *)(shape_ref + 0x0c), &box);
    } else {
        return 0;
    }

    /* The box must overlap the grid (the comparisons are written so that a NaN fails). */
    if (!(grid->max.x > box.min.x) || !(grid->max.y > box.min.y) || !(grid->max.z > box.min.z)) {
        return 0;
    }
    if (!(box.max.x > grid->min.x) || !(box.max.y > grid->min.y) || !(box.max.z > grid->min.z)) {
        return 0;
    }

    grid = g_world->mem.grid;
    if (grid->min.x > box.min.x) {
        box.min.x = grid->min.x;
    }
    if (grid->min.y > box.min.y) {
        box.min.y = grid->min.y;
    }
    if (grid->min.z > box.min.z) {
        box.min.z = grid->min.z;
    }
    if (box.max.x > grid->max.x) {
        box.max.x = grid->max.x;
    }
    if (box.max.y > grid->max.y) {
        box.max.y = grid->max.y;
    }
    if (box.max.z > grid->max.z) {
        box.max.z = grid->max.z;
    }

    Grid_BoxToCellRange(out, &box);

    if (out->min_x == out->max_x) {
        return 0;
    }
    if (out->min_y == out->max_y) {
        return 0;
    }
    return (out->min_z != out->max_z) ? 1 : 0;
}
