#include "game.h"

/* Offers each object in use to WorldObject_CheckPickup. After a pickup is taken the walk starts again from the
 * head of the list, since the list may have changed. */
void World_UpdateObjectPickups(void)
{
    GameWorld *world = g_world;
    WorldObject *obj;

    if (world->mem.objects.used == 0) {
        return;
    }
    obj = (WorldObject *)world->mem.objects.active;
    while (obj != NULL) {
        if (WorldObject_CheckPickup(obj) == 0) {
            obj = obj->next;
        } else {
            obj = (WorldObject *)g_world->mem.objects.active;
        }
    }
}
