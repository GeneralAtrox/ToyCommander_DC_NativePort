#include "game.h"

/* Per-frame update of the shared (menu) world: makes it the current world, copies its head words, runs the
 * script slots and hooks, and updates the sound unless a scene is running and not paused. */
void SharedWorld_Update(void)
{
    GameWorld *world = &g_sharedWorld;
    const u32 *head_words;
    Vec3 listener_vel;
    u32 flags;

    g_world = world;
    g_slotPool = WORLD_SLOT_POOL(world);

    head_words = (const u32 *)world;
    g_sharedWorldHead[0] = head_words[0];
    g_sharedWorldHead[1] = head_words[1];
    g_sharedWorldHead[2] = head_words[2];

    Slots_RunScripts();
    World_RunHookKindFns();

    flags = g_gameFlags;
    if ((flags & GAME_FLAG_CHEAT_08) == 0 || (g_gameFlags & GAME_FLAG_CHEAT_10) != 0) {
        listener_vel.x = 0.0f;
        listener_vel.y = 0.0f;
        listener_vel.z = 0.0f;
        Sound_Update(&listener_vel);
    }
}
