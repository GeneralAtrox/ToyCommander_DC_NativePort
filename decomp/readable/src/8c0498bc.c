#include "game.h"

/* Lays out the level's grid objects from buffer (rounded up to 4 bytes): each gets a zone record, its own grid
 * node, and an identity scale for its node transform. Returns the first byte after the array. */
u8 *World_InitGridObjects(u8 *buffer)
{
    GameWorld *world = g_world;
    GridObject *objects;
    GridObject *object;
    Zone *zone;
    s32 count;

    objects = (GridObject *)((((uintptr_t)buffer) + 3U) & ~(uintptr_t)3U);
    world->grid_objects = objects;
    zone = WORLD_ZONES(world);
    count = world->grid_object_count;

    object = objects;
    while (count > 0) {
        Transform *cached;

        object->unknown_00 = 0;
        object->zone = zone;
        object->grid.type = GRID_OBJECT_NODE_TYPE;
        object->grid.owner = object;
        object->grid.xf = NULL;
        object->grid.insert = GridNode_InsertOccluderLinks;
        object->grid.remove = GridNode_RemoveOccluderLinks;

        cached = (Transform *)object->grid.cached_xf;
        cached->pos.x = 0.0f;
        cached->pos.y = 0.0f;
        cached->pos.z = 0.0f;
        Mat3_SetScale(&cached->rot, 1.0f);

        zone = (Zone *)((u8 *)zone + zone->unknown_08);
        object++;
        count--;
    }

    return (u8 *)object;
}
