#include "game.h"

/* Makes g_sharedWorld the current world, saves its first three words in g_sharedWorldHead, then applies
 * the camera projection and runs the entity hooks. */
void World_UseShared(void)
{
    u32 *shared_words;
    s32 i;

    g_world = &g_sharedWorld;
    shared_words = (u32 *)&g_sharedWorld;
    for (i = 0; i < 3; i++) {
        g_sharedWorldHead[i] = shared_words[i];
    }

    Camera_ApplyProjection();
    World_RunEntityHooks();
}
