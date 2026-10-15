#include "game.h"

/* Scales the acceleration of every gravity zone (push and set kinds) by a fixed factor. Zones are variable-size
 * records; the size of each is stored in the record. */
void Scene_ScaleGravityZones(void)
{
    GameWorld *world;
    Zone *zone;
    f32 scale;
    s32 zone_count;
    s32 index;

    scale = 0.00019999997f;
    world = g_world;
    zone_count = world->grid_object_count;
    zone = world->zones;
    for (index = 0; index < zone_count; index++) {
        if (zone->kind == ZONE_KIND_GRAVITY_PUSH || zone->kind == ZONE_KIND_GRAVITY_SET) {
            zone->data.accel.scale = zone->data.accel.scale * scale;
        }
        zone = (Zone *)((u8 *)zone + zone->unknown_08);
    }
}
