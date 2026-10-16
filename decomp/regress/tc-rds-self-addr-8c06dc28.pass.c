#include "game.h"

/* The movie player's audio-hook installer (TC 8c06dc28). It stores its own address in the player's hook table at
 * +0x34. Every other function is a mocked callee whose name is its guest address, but the function under test is
 * compiled here, so its name is a host address; the runtime reports a stored or returned host address of the
 * function under test as its guest address (rd_set_self, batch 28; before, 96/96 vectors differed there). */
s32 Lib_MovieInstallUserHooks(u8 *player)
{
    void *ring;
    u32 i;

    if (g_movieAudioUsers++ == 0) {
        (void)Sdk_MovieSndStart(1u, 1u);
    }
    ring = Sdk_MovieSndRingCreate(0u, 0u, 0x9000u, 8u, 2, 0u);
    *(u32 *)(player + 0x18) = (u32)(uintptr_t)ring;
    if (ring != NULL) {
        for (i = 0; i < 2; i++) {
            u32 block = (u32)(uintptr_t)Mem_Alloc(0x12020u);
            *(u32 *)(player + 0x228 + i * 4) = block;
            *(u32 *)(player + 0x220 + i * 4) = (block + 31u) & ~31u;
        }
    }
    *(u32 *)(player + 0x34) = (u32)(uintptr_t)Lib_MovieInstallUserHooks;
    *(u32 *)(player + 0x38) = (u32)(uintptr_t)Lib_MovieAudioShutdown;
    *(u32 *)(player + 0x3c) = (u32)(uintptr_t)Lib_MovieAudioOpen;
    *(u32 *)(player + 0x40) = (u32)(uintptr_t)Lib_MovieAudioClose;
    *(u32 *)(player + 0x44) = (u32)(uintptr_t)Lib_MovieAudioUpdate;
    *(u32 *)(player + 0x48) = (u32)(uintptr_t)Lib_MovieAudioStart;
    *(u32 *)(player + 0x4c) = (u32)(uintptr_t)Lib_MovieAudioStop;
    *(u32 *)(player + 0x50) = (u32)(uintptr_t)Lib_MovieAudioGetTime;
    return 0;
}
