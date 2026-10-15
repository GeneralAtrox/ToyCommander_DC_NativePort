#include "game.h"

/* Takes the oldest pending kind-A event of an entity whose key matches, frees it and returns its data.
 * Returns -1 when the world has no events, the entity has none, or none of them matches. */
s32 EntityEvent_TakeA(s32 entity_id, s32 key)
{
    GameWorld *world = g_world;
    WorldPool *pool = &WORLD_MEMORY(world)->events;
    Entity *entity;
    EntityEvent *cur;
    EntityEvent *prev;
    EntityEvent *best;
    EntityEvent *best_prev;
    u32 best_seq;
    u32 remaining;
    s32 ret;

    if (pool->used == 0) {
        return -1;
    }
    entity = world->entities[entity_id - 1];
    if (ENTITY_EVENT_COUNT(entity) == 0) {
        return -1;
    }

    /* Walk the active list until every pending event of this entity has been seen; keep the oldest match. */
    best = 0;
    best_prev = 0;
    best_seq = 0xffffffffu;
    remaining = ENTITY_EVENT_COUNT(entity);
    prev = 0;
    cur = pool->active;
    while (cur != 0) {
        if (cur->entity_id == entity_id) {
            if ((cur->flags & ENTITY_EVENT_KIND_A) != 0 && cur->seq < best_seq) {
                /* Key 0 matches any key, like ENTITY_EVENT_ANY_KEY. */
                if (key == ENTITY_EVENT_ANY_KEY || key == 0 || cur->key == key) {
                    best = cur;
                    best_prev = prev;
                    best_seq = cur->seq;
                }
            }
            remaining -= 1u;
            if (remaining == 0u) {
                break;
            }
        }
        prev = cur;
        cur = cur->next;
    }

    ret = -1;
    if (best != 0) {
        ret = best->data;
        if (best_prev == 0) {
            pool->active = best->next;
        } else {
            best_prev->next = best->next;
        }
        best->flags = 0u;
        ENTITY_EVENT_COUNT(entity) -= 1u;
        pool->used -= 1;
        if (pool->free_hint == 0 || best < (EntityEvent *)pool->free_hint) {
            pool->free_hint = best;
        }
    }

    EntityEvent_ClearMarks(entity_id);
    return ret;
}
