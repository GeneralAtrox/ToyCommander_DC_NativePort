#include "game.h"

/* Points the camera at an entity. Outside the level world only the camera entity is set. In the level world a
 * non-zero entity_id also sets the viewport's projection from the entity and records the entity and player on the
 * viewport; entity_id 0 undoes that for a viewport that is following a unit. */
void Viewport_UseCameraEntity(s32 entity_id, s32 player)
{
    GameWorld *world = g_world;
    Entity *entity = NULL;
    Viewport *viewport;
    EntityExtBase *ext;
    s32 fov;

    if (world != &g_levelWorld) {
        if (entity_id != ENTITY_NONE) {
            entity = world->entities[entity_id - 1];
            if (entity->desc->kind != 4) {
                return;
            }
        }
        Camera_SetEntity(entity);
        return;
    }

    viewport = Viewport_ForPlayer(0, (Viewport *)(uintptr_t)player);
    if (viewport == NULL) {
        return;
    }

    world = g_world;
    if (entity_id != ENTITY_NONE) {
        entity = world->entities[entity_id - 1];
        if (entity->desc->kind != 4) {
            return;
        }
        ext = entity->ext.base;
        fov = *(s32 *)((u8 *)ext + 0x54);
        Viewport_SetupProjections(viewport, fov);
        /* The viewport's camera entity and player (not declared in Viewport). */
        *(Entity **)((u8 *)viewport + 0x94) = entity;
        *(s32 *)((u8 *)viewport + 0x98) = player;
        return;
    }

    if (viewport->followed == NULL) {
        return;
    }
    *(Entity **)((u8 *)viewport + 0x94) = NULL;
    *(s32 *)((u8 *)viewport + 0x98) = 0;
    Viewport_SetupProjections(viewport, PROJ_DEFAULT_FOV);
    Viewport_SnapCameraToMount(viewport);
}
