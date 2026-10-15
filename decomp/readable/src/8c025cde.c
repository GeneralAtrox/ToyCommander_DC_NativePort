#include "game.h"

/* Clears the light list, then adds the first lit directional light on the world's grid list. */
void Lights_ResetToFirst(void)
{
    GameWorld *world;
    Entity *entity;
    Light *light;

    Light_SetList(NULL);
    world = g_world;
    entity = world->grid_list;
    while (entity != NULL) {
        light = (Light *)entity->body;
        if ((light->flags & (LIGHT_ON | LIGHT_DIRECTIONAL)) == (LIGHT_ON | LIGHT_DIRECTIONAL)) {
            Light_AddToList(light);
            return;
        }
        entity = ENTITY_EXT_GRID_NEXT(entity->ext.base);
    }
}
