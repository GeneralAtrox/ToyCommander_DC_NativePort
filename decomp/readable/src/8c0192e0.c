#include "game.h"

/* One pool C item: while it is far from its target it hops along its forward axis, then it is submitted as a
 * mesh node for drawing. */
static void WorldItemC_Update(WorldItemC *item)
{
    MeshNode node = {0};
    const WeaponDef *def;
    Vec3 forward;
    s32 mesh_id;
    f32 dist;
    f32 moved;
    f32 step;
    f32 remain;
    f32 jitter;
    f32 advance;

    if ((item->flags & (WORLD_ITEM_C_PENDING | WORLD_ITEM_C_DRAWN)) == 0) {
        return;
    }
    item->flags = (item->flags & ~WORLD_ITEM_C_PENDING) | WORLD_ITEM_C_DRAWN;

    def = (const WeaponDef *)(uintptr_t)(u32)item->arg_0c;
    mesh_id = WeaponDef_GetMeshId(def, item->arg_10);
    if (mesh_id == 0) {
        return;
    }

    dist = sh4_fsqrt_rm(Vec3_DistanceSq(&item->target, &item->pos));
    moved = dist;
    if (dist > 100.0f) {
        step = dist * 0.29999998f;
        remain = dist - step;
        jitter = (f32)rand() * 0.06103702f;
        advance = Math_LerpProgress(0.0f, remain, 2000.0f, jitter);

        forward.x = item->rot.row[0].z;
        forward.y = item->rot.row[1].z;
        forward.z = item->rot.row[2].z;
        item->pos.x = item->pos.x + advance * forward.x;
        item->pos.y = item->pos.y + advance * forward.y;
        item->pos.z = item->pos.z + advance * forward.z;
        moved = step;
    }

    JointPoses_Reset(2, (JointPose *)&g_itemCDraw);
    node.mesh = World_GetMesh(mesh_id);
    node.xform.rot = item->rot;
    node.xform.pos = item->pos;
    node.flags = 6;

    g_itemCDraw.dist = moved;
    Scratch_Mark();
    MeshNode_Update(&node, (u32)(uintptr_t)&g_itemCDraw, MESH_UPDATE_A | MESH_UPDATE_C);
    Scratch_Release();

    sh4_set_r(14, sh4_r(14));
    MeshNode_Draw(&node, 2);
}

/* Per-frame world update: runs the frame callbacks, then updates and draws the pool C items. */
void World_UpdateFrame(f32 arg)
{
    WorldItemC *item;

    sh4_set_r(14, sh4_r(14));
    Grid_VisitVisibleCells();
    World_RunMeshListCallbacks();
    World_DrawShadows();
    Lights_ResetToFirst();

    if ((g_gameFlags & GAME_FLAG_PAUSED) != 0) {
        Effects_Draw(g_pauseTime, arg);
    } else {
        Effects_Draw(g_gameTime, arg);
    }

    g_materialOverride = 0;
    g_materialOverrideWeight = 0.0f;

    if (WORLD_MEMORY(g_world)->pool_c.used == 0) {
        return;
    }
    PvrHeader_Submit(&g_pvrHeaders[0]);
    for (item = (WorldItemC *)WORLD_MEMORY(g_world)->pool_c.active; item != 0; item = item->next) {
        WorldItemC_Update(item);
    }
}
