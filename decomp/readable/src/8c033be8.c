#include "game.h"

/* Clears the mark of the entity's pending events. The entity says how many are pending, so the walk over the
 * event list stops once that many have been cleared. */
void EntityEvent_ClearMarks(s32 entity_id)
{
    GameWorld *world = g_world;
    WorldPool *events = &WORLD_MEMORY(world)->events;
    Entity *entity;
    u32 remaining;
    EntityEvent *event;

    if (events->used == 0) {
        return;
    }
    if (entity_id == 0) {
        return;
    }
    entity = world->entities[(u32)entity_id - 1u];
    remaining = ENTITY_EVENT_COUNT(entity);
    if (remaining == 0u) {
        return;
    }
    event = (EntityEvent *)events->active;
    while (event != 0) {
        if (event->entity_id == entity_id) {
            event->mark = 0u;
            remaining = remaining - 1u;
            if (remaining == 0u) {
                return;
            }
        }
        event = event->next;
    }
}
