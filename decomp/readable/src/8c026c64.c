#include "game.h"

/* Empties one entity list: no head, the tail points at the head, and no count. */
static void EntityList_Reset(EntityList *list)
{
    list->head = NULL;
    list->tail = &list->head;
    list->count = 0;
}

/* Empties every entity list of the current world (grid, hooks, mesh, pickups, lists A, K8, B, K10..K12). */
void World_ResetEntityLists(void)
{
    GameWorld *world = g_world;

    EntityList_Reset(WORLD_LIST_GRID(world));
    EntityList_Reset(WORLD_LIST_HOOKS(world));
    EntityList_Reset(WORLD_LIST_MESH(world));
    EntityList_Reset(WORLD_LIST_PICKUPS(world));
    EntityList_Reset(WORLD_LIST_A(world));
    EntityList_Reset(WORLD_LIST_K8(world));
    EntityList_Reset(WORLD_LIST_B(world));
    EntityList_Reset(WORLD_LIST_K10(world));
    EntityList_Reset(WORLD_LIST_K11(world));
    EntityList_Reset(WORLD_LIST_K12(world));
}
