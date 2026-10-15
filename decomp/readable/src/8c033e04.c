#include "game.h"

/* Ages the queued events of an entity by one frame. An event already at ENTITY_EVENT_MAX_AGE is unlinked from
 * the world's event list and freed. Only as many events are visited as the entity has queued. */
void Entity_ExpireEvents(s32 entity_id)
{
    GameWorld *world;
    WorldPool *events;
    Entity *entity;
    EntityEvent *event;
    EntityEvent **link;
    u32 remaining;

    world = g_world;
    if (world->mem.events.used == 0) {
        return;
    }
    if (entity_id == ENTITY_NONE) {
        return;
    }

    entity = world->entities[entity_id - 1];
    remaining = entity->event_count;
    if (remaining == 0) {
        return;
    }

    events = &world->mem.events;
    link = (EntityEvent **)&events->active;
    event = *link;
    while (event != NULL) {
        if (event->entity_id == entity_id) {
            if ((s32)event->mark < ENTITY_EVENT_MAX_AGE) {
                event->mark++;
            } else {
                *link = event->next;
                event->flags = 0;
                entity->event_count--;
                events->used--;
                if (events->free_hint == NULL ||
                    (uintptr_t)event < (uintptr_t)events->free_hint) {
                    events->free_hint = event;
                }
            }
            remaining--;
            if (remaining == 0) {
                return;
            }
        }
        link = &event->next;
        event = event->next;
    }
}
