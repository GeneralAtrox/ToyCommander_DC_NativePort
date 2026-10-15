#include "game.h"

/* Checks every active pickup on the world's pickup list for being taken. */
void World_UpdatePickups(void)
{
    GameWorld *world = g_world;
    Entity *pickup;

    if (world->pickup_count == 0) {
        return;
    }

    pickup = world->pickups;
    while (pickup != NULL) {
        PickupExt *ext = (PickupExt *)pickup->ext.base;

        if ((pickup->state_flags & ENTITY_STATE_HALTED) == 0 && *(u32 *)((u8 *)ext + 0xd0) == 0) {
            Pickup_CheckTaken(pickup);
        }
        pickup = *(Entity **)((u8 *)ext + 0xd4);
    }
}
