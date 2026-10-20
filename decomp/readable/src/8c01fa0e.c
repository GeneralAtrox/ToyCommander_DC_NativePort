#include "game.h"

/* Points the camera at a callback entity (kind 4) and gives it the entity's projection. With entity_id 0 it
 * resets the camera instead. Outside the level world, only the camera entity is set. */
void Viewport_UseCameraEntity(s32 entity_id, s32 player)
{
    Entity *entity = NULL;
    Viewport *vp;

    if (g_world != &g_levelWorld) {
        if (entity_id != 0) {
            entity = g_world->entities[entity_id - 1];
            if (entity->desc->kind != ENTITY_KIND_CALLBACK) {
                return;
            }
        }
        Camera_SetEntity(entity);
        return;
    }

    vp = Viewport_ForPlayer(0, (Viewport *)(uintptr_t)(u32)player);
    if (vp == NULL) {
        return;
    }

    if (entity_id != 0) {
        entity = g_world->entities[entity_id - 1];
        if (entity->desc->kind != ENTITY_KIND_CALLBACK) {
            return;
        }
        Viewport_SetupProjections(vp, entity->ext.base->grid_on);
        vp->hud_off = (u32)(uintptr_t)entity;
        vp->unknown_98 = (u32)player;
        return;
    }

    if (vp->followed == NULL) {
        return;
    }
    vp->hud_off = 0u;
    vp->unknown_98 = 0u;
    Viewport_SetupProjections(vp, PROJ_DEFAULT_FOV);
    Viewport_SnapCameraToMount(vp);
}
