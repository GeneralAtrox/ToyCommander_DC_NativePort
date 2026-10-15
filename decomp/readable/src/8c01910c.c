#include "game.h"

/* Sound and listener update for the single-listener case: the listener is the view of player passthrough,
 * and its velocity is the camera's movement this step. */
static void Scene_UpdateSingleListener(u32 passthrough)
{
    Viewport *view;
    Vec3 listener_vel;
    f32 inv_step;

    view = Viewport_ForPlayer(0, (Viewport *)(uintptr_t)passthrough);
    Camera_SetTransform(&view->cam_xf);

    inv_step = 1.0f / g_timeStep;
    listener_vel.x = (view->cam_xf.pos.x - view->prev_cam_xf.pos.x) * inv_step;
    listener_vel.y = (view->cam_xf.pos.y - view->prev_cam_xf.pos.y) * inv_step;
    listener_vel.z = (view->cam_xf.pos.z - view->prev_cam_xf.pos.z) * inv_step;

    g_soundDopplerScale = 30.0f;
    SoundChan_Update();
    Sound_Update(&listener_vel);
}

/* Per-frame scene update: the world simulation in order, then the sounds and the animated HUD texture. */
void Scene_Update(f32 step, u32 passthrough)
{
    GameWorld *world;
    WorldMemory *mem;
    s32 i;

    g_world = &g_levelWorld;
    g_slotPool = &g_levelWorld.slot_pool;

    if (g_gameMode != 0) {
        srand(13);
    }

    world = g_world;
    for (i = 0; i < 3; i++) {
        g_sharedWorldHead[i] = world->header_words[i];
    }

    Slots_RunScripts();
    World_WakeChangedEntities();

    world = g_world;
    mem = &world->mem;
    mem->heap_cur = mem->heap_mark;
    g_scratchCur = mem->heap_mark;
    g_scratchBase = mem->heap_mark;

    Physics_UpdateListA();
    World_RunEntityFrames();
    Units_UpdateTrackBodies(step);
    World_StepPhysics(step);
    Units_UpdateDisabledBodies();
    World_RunListAFollowers();
    World_CollideListA();
    Viewports_UpdateTargets();
    World_UpdatePickups();
    World_UpdateObjects();
    World_UpdateObjectPickups();
    Projectiles_Update();
    Projectiles_CheckCollisions();
    Tracers_Update();
    World_RefreshMeshList();

    if (g_frameTicks != 0) {
        if (g_sceneIsGroup9 != 0) {
            SoundChan_Update();
            Sound_UpdateMulti(g_activeViewCams, g_activeViewCamCount);
        } else {
            Scene_UpdateSingleListener(passthrough);
        }
        Hud_UpdateAnimTexture();
    }
}
