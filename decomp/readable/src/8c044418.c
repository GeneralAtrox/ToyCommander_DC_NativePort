#include "game.h"

/* Adds the mesh offset, turned by the body's rotation, to the body's position. */
static void GridEntity_AddMeshOffset(RigidBody *body)
{
    Vec3 offset;

    Mat3_MulVec3(&offset, &body->xform.rot, &MESH_OFFSET(body->model));
    body->xform.pos.x = body->xform.pos.x + offset.x;
    body->xform.pos.y = body->xform.pos.y + offset.y;
    body->xform.pos.z = body->xform.pos.z + offset.z;
    body->node_flags |= MESH_NODE_POS_SET;
}

/* Called for a grid node whose cells are off the grid. An entity goes back to its start pose and plays the teleport
 * effect; a halted entity, a projectile or a world object is dropped. Returns 1 when the node stays (it is in the grid,
 * or its entity was moved back), 0 otherwise. */
s32 GridNode_HandleOutOfGrid(const GridRange *cells, GridNode *node)
{
    GameWorld *world;
    SpatialGrid *grid;
    u32 type;
    Entity *entity;
    RigidBody *body;
    EntityExtBase *ext;
    const EffectDef *effect;
    s32 *angles;
    s32 had_offset;
    f32 accel_unit;

    type = node->type;
    if (type != 1 && type != 3 && type != 5 && type != 6) {
        return 0;
    }

    world = g_world;
    grid = world->mem.grid;
    if (cells->min_x < grid->dim_x && cells->min_y < grid->dim_y && cells->min_z < grid->dim_z &&
        cells->max_x <= grid->dim_x && cells->max_y <= grid->dim_y && cells->max_z <= grid->dim_z &&
        GridRange_IsOffGrid(cells) == 0) {
        return 1;
    }

    if (type == 3) {
        entity = (Entity *)node->owner;
        entity->state_flags |= ENTITY_STATE_HALTED;
        return 0;
    }
    if (type == 5) {
        Projectile_Free((Projectile *)node->owner);
        return 0;
    }
    if (type == 6) {
        World_FreeObject((WorldObject *)node->owner);
        return 0;
    }

    entity = (Entity *)node->owner;
    body = entity->body;
    ext = entity->ext.base;

    /* Kind 5 and up: the body is a MeshNode or RigidBody, whose position may include the mesh offset. */
    had_offset = 0;
    if (entity->desc->kind >= 5 && (body->node_flags & MESH_NODE_POS_SET) != 0) {
        body->node_flags &= ~MESH_NODE_POS_SET;
        had_offset = 1;
    }

    body->xform.pos = ENTITY_EXT_START_POS(ext);
    angles = ENTITY_EXT_START_ROT(ext);
    Mat3_FromEuler(&body->xform.rot, angles[0], angles[1], angles[2]);
    if (had_offset && body->model != NULL) {
        GridEntity_AddMeshOffset(body);
    }

    /* The exact float at 0x8c044638, not ACCEL_SCALE_UNIT (0.0002f). */
    accel_unit = 0.00019999997f;
    if ((entity->state_flags & 0x20u) != 0) {
        ENTITY_EXT_ACCEL(ext).dir = ENTITY_EXT_ACCEL_DIR_INIT(ext);
        ENTITY_EXT_ACCEL(ext).scale = ENTITY_EXT_ACCEL_SCALE_INIT(ext) * accel_unit;
        ENTITY_EXT_GRAVITY_ZONE(ext) = 0;
    }

    if ((entity->state_flags & ENTITY_STATE_STEERED) != 0) {
        UNIT_DEFAULT_ACCEL(entity->ext.unit).dir = ENTITY_EXT_ACCEL_DIR_INIT(ext);
        UNIT_DEFAULT_ACCEL(entity->ext.unit).scale = ENTITY_EXT_ACCEL_SCALE_INIT(ext) * accel_unit;
        Unit_ClearBeams(entity);
    }

    Entity_PlaySoundAt(entity, SOUND_TELEPORT, &body->xform.pos);

    effect = World_GetEffectDef(EFFECT_TELEPORT);
    Effect_Spawn(effect, 0, &body->xform, NULL, 0, 0, NULL);
    return 1;
}
