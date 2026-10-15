#include "game.h"

/* Takes the oldest kind B event posted to entity_id whose key matches (ENTITY_EVENT_ANY_KEY matches any key,
 * key 0 matches nothing) out of the event pool. Returns its data, or -1 if there is none. The entity's
 * ClearMarks runs either way. */
s32 EntityEvent_TakeB(s32 entity_id, s32 key)
{
    GameWorld *world = g_world;
    WorldPool *events = &WORLD_MEMORY(world)->events;
    Entity *entity;
    EntityEvent *ev;
    EntityEvent *prev = NULL;
    EntityEvent *taken = NULL;
    EntityEvent *taken_prev = NULL;
    u32 pending;
    u32 best_seq = 0xffffffffu;
    s32 data = -1;

    if (events->used == 0 || key == 0) {
        return -1;
    }

    entity = world->entities[entity_id - 1];
    if (ENTITY_EVENT_COUNT(entity) == 0) {
        return -1;
    }

    /* Scan the entity's events, newest first, and stop after the last one of them. */
    pending = ENTITY_EVENT_COUNT(entity);
    ev = (EntityEvent *)events->active;
    while (ev != NULL) {
        if (ev->entity_id == entity_id) {
            if ((ev->flags & ENTITY_EVENT_KIND_B) != 0 && ev->seq < best_seq &&
                (key == ENTITY_EVENT_ANY_KEY || ev->key == key)) {
                taken = ev;
                taken_prev = prev;
                best_seq = ev->seq;
            }
            pending -= 1u;
            if (pending == 0) {
                break;
            }
        }
        prev = ev;
        ev = ev->next;
    }

    if (taken != NULL) {
        data = taken->data;
        if (taken_prev == NULL) {
            events->active = taken->next;
        } else {
            taken_prev->next = taken->next;
        }
        taken->flags = 0;
        ENTITY_EVENT_COUNT(entity) -= 1u;
        events->used -= 1;
        if (events->free_hint == NULL || taken < (EntityEvent *)events->free_hint) {
            events->free_hint = taken;
        }
    }

    EntityEvent_ClearMarks(entity_id);
    return data;
}
