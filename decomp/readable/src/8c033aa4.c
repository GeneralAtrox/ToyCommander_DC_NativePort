#include "game.h"

/* Empties the entity event queue of the current world: no event in use, the sequence counter back to 0, and
 * the whole item array zeroed. */
void World_ResetEvents(void)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);
    WorldPool *events = &mem->events;

    events->used = 0;
    mem->next_event_seq = 0;
    events->active = 0;
    events->free_hint = events->items;
    Mem_Zero(events->items, (u32)(events->capacity * sizeof(EntityEvent)));
}
