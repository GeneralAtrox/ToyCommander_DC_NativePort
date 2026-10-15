#include "game.h"

/* Adds the directional lights that are on to the light list. Walks the world's grid list, which is linked
 * through each entity's kind data (ENTITY_EXT_GRID_NEXT). */
void Lights_AddWorldLights(void)
{
    GameWorld *world = g_world;
    Entity *entity = world->grid_list;

    while (entity != NULL) {
        Light *light = (Light *)entity->body;

        if ((light->flags & (LIGHT_ON | LIGHT_DIRECTIONAL)) == (LIGHT_ON | LIGHT_DIRECTIONAL)) {
            Light_AddToList(light);
        }
        entity = ENTITY_EXT_GRID_NEXT(entity->ext.base);
    }
}
