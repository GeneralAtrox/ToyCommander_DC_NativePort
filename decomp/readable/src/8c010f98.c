#include "game.h"

/* Takes a free WorldObject from the object pool and links it into the in-use list. The object gets a grid node
 * and a mesh node at its position, its poses and animation are reset, and it is inserted into the grid. If the
 * grid refuses it, the object is freed again. */
s32 World_SpawnObject(const Vec3 *pos, s32 mesh_id, s32 res_id, s32 count, u32 value)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);
    WorldObject *obj;
    MeshNode *node;
    LibAnimCtrl *anim_ctrl;
    Transform *cached;
    Mesh *mesh;
    void *anim;
    Vec3 offset;
    s32 index;
    u32 update_arg;

    if (mem->objects.capacity == mem->objects.used) {
        return 0;
    }
    if (mesh_id == 0) {
        return 0;
    }
    if (count < 1 || count > WORLD_OBJECT_COUNT_MAX) {
        return 0;
    }

    /* Reuse the last freed object, else the first one not in use. */
    obj = (WorldObject *)mem->objects.items;
    if (mem->objects.free_hint != NULL) {
        obj = (WorldObject *)mem->objects.free_hint;
        mem->objects.free_hint = NULL;
    } else if (mem->objects.capacity > 0) {
        index = 0;
        do {
            if (obj->in_use == 0) {
                break;
            }
            index += 1;
            obj += 1;
        } while (index < mem->objects.capacity);
    }

    obj->next = (WorldObject *)mem->objects.active;
    mem->objects.active = obj;
    mem->objects.used += 1;

    obj->in_use = 1;
    obj->count = count;
    obj->value_c8 = value;
    obj->unknown_000 = 0;

    obj->grid.type = WORLD_OBJECT_GRID_TYPE;
    obj->grid.owner = obj;
    node = WORLD_OBJECT_NODE(obj);
    obj->grid.xf = &node->xform;
    obj->grid.insert = GRID_INSERT_OBJECT;
    obj->grid.remove = GRID_REMOVE_OBJECT;

    /* The cached copy of the node's transform starts at the origin, unrotated. */
    cached = (Transform *)obj->grid.cached_xf;
    cached->pos.x = 0.0f;
    cached->pos.y = 0.0f;
    cached->pos.z = 0.0f;
    Mat3_SetScale(&cached->rot, 1.0f);

    mesh = World_GetMesh(mesh_id);
    node->mesh = mesh;
    node->flags = 2u; /* MESH_NODE_CULL */
    node->data_38 = NULL;

    anim_ctrl = WORLD_OBJECT_ANIM_CTRL(obj);
    for (index = 0; index < ANIM_CTRL_POSE_BUF_COUNT; index++) {
        JointPoses_Reset(30, ANIM_CTRL_POSE_BUF(anim_ctrl, index));
    }

    if (res_id > 0) {
        anim = World_GetAnim(res_id);
    } else {
        anim = NULL;
    }
    Anim_Start(node, anim_ctrl, anim, g_gameTime);

    node->xform.pos = *pos;
    Mat3_SetScale(&node->xform.rot, 1.0f);

    /* Move the node centre by the rotated mesh offset, once. */
    if (node->mesh != NULL && (node->flags & MESH_NODE_POS_SET) == 0) {
        Mat3_MulVec3(&offset, &node->xform.rot, &node->mesh->offset);
        node->xform.pos.x = node->xform.pos.x + offset.x;
        node->xform.pos.y = node->xform.pos.y + offset.y;
        node->xform.pos.z = node->xform.pos.z + offset.z;
        node->flags |= MESH_NODE_POS_SET;
    }

    /* The mesh update uses the scratch area; keep the caller's scratch cursor across it. */
    g_scratchCur = WORLD_MEMORY(g_world)->heap_cur;
    update_arg = (u32)WorldObject_GetUpdateArg(obj);
    MeshNode_Update(node, update_arg, MESH_UPDATE_A | MESH_UPDATE_B);
    WORLD_MEMORY(g_world)->heap_cur = g_scratchCur;

    if (GridNode_Insert(&obj->grid) == 0) {
        World_FreeObject(obj);
    }
    return 0;
}
