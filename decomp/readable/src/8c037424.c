#include "game.h"

/* Checks each pickup that is not halted and not waiting to respawn, walking the world's pickup list. */
void World_UpdatePickups(void)
{
    GameWorld *world;
    Entity *pickup;
    PickupExt *ext;

    world = g_world;
    if (world->pickup_count == 0) {
        return;
    }

    pickup = world->pickups;
    while (pickup != NULL) {
        ext = ENTITY_PICKUP_EXT(pickup);
        if ((pickup->state_flags & ENTITY_STATE_HALTED) == 0 && ext->respawn_time == 0) {
            Pickup_CheckTaken(pickup);
        }
        pickup = ext->next;
    }
}
