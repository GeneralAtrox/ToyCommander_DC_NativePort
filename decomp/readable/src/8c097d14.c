#include "game.h"

/* Resets a stream state and seeks it to entry `index` of its table (12-byte entries: offset, size): reads the
 * sector holding the entry's start, then works out the read position within the sector buffer. */
void Lib_MovieSeekEntry(void *stream, s32 index)
{
    u32 param_1 = (u32)(uintptr_t)stream;
    u32 *state = (u32 *)(uintptr_t)param_1;
    u8 *owner;
    u32 base;
    u32 *entry;
    u32 sector;
    u32 *word;
    u32 block_size;
    u32 start_mod;
    u32 end_mod;

    state[0x5c] = 0;
    state[0x5b] = 0;
    state[0x1e] = 0;
    for (word = &state[0x1f]; word < &state[0x1f + 0xf0 / 4]; word += 3) {
        word[0] = 0;
        word[1] = 0;
        word[2] = 0;
    }

    state[0x12] = (u32)index;
    entry = (u32 *)(uintptr_t)(state[0xe] + (u32)index * 12u);
    owner = (u8 *)(uintptr_t)state[0];
    base = *(u32 *)(owner + 0xc4);
    sector = (base + entry[0]) & ~(u32)(FS_SECTOR_SIZE - 1);

    Gd_StreamSeek((void *)(uintptr_t)*(u32 *)(owner + 0x6c), sector, 0);

    base = *(u32 *)((u8 *)(uintptr_t)state[0] + 0xc4) + 4u;
    state[8] = base;
    state[9] = base;
    state[0x1a] = sector;
    state[0x18] = Shc_ModU32(state[5], sector);

    block_size = state[5];
    start_mod = Shc_ModU32(block_size, entry[0] + state[8]);
    if (start_mod + entry[1] > block_size) {
        end_mod = Shc_ModU32(state[5], state[0x1a]);
        if (state[0x18] < end_mod) {
            state[0x18] += state[5];
        }
    }
}
