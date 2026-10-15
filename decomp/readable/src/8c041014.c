#include "game.h"

/* Returns the sample record for a 1-based sample id. Ids with RES_SHARED_ID are looked up in the shared world.
 * The record stride is the guest's 0x18 bytes, so the address is computed as a 32-bit value. */
LibSoundSample *World_GetSoundSample(s32 sample_id, const void *unused_ctx)
{
    GameWorld *world;
    LibSoundSample *samples;
    u32 index;
    u32 address;

    (void)unused_ctx;
    if (sample_id <= 0) {
        return NULL;
    }
    index = (u32)sample_id - 1u;
    if ((index & RES_SHARED_ID) != 0) {
        world = &g_sharedWorld;
        index &= ~RES_SHARED_ID;
    } else {
        world = &g_levelWorld;
    }
    samples = world->sound_samples;
    address = (u32)(uintptr_t)samples + index * 0x18u;
    return (LibSoundSample *)(uintptr_t)address;
}
