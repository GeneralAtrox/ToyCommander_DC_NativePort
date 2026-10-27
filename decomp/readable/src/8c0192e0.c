#include "game.h"

/* Draws the frame's effects, then moves each pending tracer item (pool C) towards its target and draws its mesh. */
void World_UpdateFrame(f32 arg)
{
    GameWorld *world;
    WorldItemC *item;
    Mesh *mesh;
    s32 mesh_id;
    f32 dist;
    f32 step;
    f32 remaining;
    f32 progress;
    struct {
        MeshNode node;
        JointXform *joints;  /* 0x48: written by MeshNode_PoseJoints (MESH_NODE_JOINTS) */
    } posed;

    /* r14 is runtime state that the callees below read. */
    sh4_set_r(14, sh4_r(14));

    Grid_VisitVisibleCells();
    World_RunMeshListCallbacks();
    World_DrawShadows();
    Lights_ResetToFirst();

    if ((g_gameFlags & GAME_FLAG_PAUSED) != 0u) {
        Effects_Draw(g_pauseTime, arg);
    } else {
        Effects_Draw(g_gameTime, arg);
    }
    g_materialOverride = NULL;
    g_materialOverrideWeight = 0.0f;

    world = g_world;
    if (world->mem.pool_c.used == 0) {
        return;
    }

    PvrHeader_Submit(g_pvrHeaders);

    item = (WorldItemC *)world->mem.pool_c.active;
    while (item != NULL) {
        if ((item->flags & (WORLD_ITEM_C_PENDING | WORLD_ITEM_C_DRAWN)) != 0u) {
            item->flags = (item->flags & ~WORLD_ITEM_C_PENDING) | WORLD_ITEM_C_DRAWN;
            mesh_id = WeaponDef_GetMeshId((const WeaponDef *)(uintptr_t)(u32)item->arg_0c, item->arg_10);

            if (mesh_id != 0) {
                dist = sh4_fsqrt_rm(Vec3_DistanceSq(&item->target, &item->pos));

                if (dist > 100.0f) {
                    /* Move 30% of the distance now; the rest is a random fraction of it, scaled by the lerp. */
                    step = dist * 0.29999998f;
                    remaining = dist - step;
                    progress = Math_LerpProgress(0.0f, remaining, 2000.0f, (f32)rand() * 0.06103702f);
                    item->pos.x = sh4_fmac(progress, item->rot.row[0].z, item->pos.x);
                    item->pos.y = sh4_fmac(progress, item->rot.row[1].z, item->pos.y);
                    item->pos.z = sh4_fmac(progress, item->rot.row[2].z, item->pos.z);
                    dist = step;
                }

                JointPoses_Reset(2, (JointPose *)&g_itemCDraw);
                mesh = World_GetMesh(mesh_id);

                posed.node.xform.rot = item->rot;
                posed.node.xform.pos = item->pos;
                posed.node.flags = MESH_NODE_CULL | MESH_NODE_VISIBLE;
                posed.node.mesh = mesh;
                posed.node.data_38 = NULL;
                posed.node.shapes = NULL;

                g_itemCDraw.dist = dist;
                Scratch_Mark();
                MeshNode_Update(&posed.node, (u32)(uintptr_t)&g_itemCDraw, MESH_UPDATE_A | MESH_UPDATE_C);
                Scratch_Release();

                sh4_set_r(14, sh4_r(14));
                MeshNode_Draw(&posed.node, 2u);
            }
        }

        item = item->next;
    }
}
