#include "game.h"

/* Adds each list B entity of kind 10 to 12 whose value_148 is set to the viewport sorting, in list order.
 * The original passes three words (entity, kind, desc); game.h declares only two parameters, so the call
 * goes through a pointer of the three-word type. */
void World_UpdateListBViews(void)
{
    GameWorld *world = g_world;
    Entity *entity = world->list_b;

    while (entity != NULL) {
        EntityExtB *ext = entity->ext.b;
        const EntityDesc *desc = entity->desc;
        u32 kind = (u32)desc->kind;

        if ((kind == 10 || kind == 11 || kind == 12) && ext->value_148 > 0) {
            ((void (*)(Entity *, u32, u32))Viewport_AddSortedEntity)(entity, kind, (u32)(uintptr_t)desc);
        }
        entity = ext->next;
    }
}
