/* The title and attract scenes' UVs from the boot ROM, without a fault per vertex. MeshIter_NextGroup passes a NULL
 * UV source for a group without MESH_GROUP_UV (the original sets r5 = 0, 8c060d5c), and slot 0 of g_meshColorFns,
 * fn_8c075224 ((u+1)/2), reads it: on the console, BIOS bytes at 0x0 and 0x4 (RESUME.md). The kit's rom_read.c
 * finishes such reads as zeros, but each one is an access violation, about 24000 a second there, and that was half
 * of an in-between frame's cost. game.json "wrap" sends the game's calls of fn_8c075224 here; a source in the boot
 * ROM reads the same zeros from a host block instead. */
#include "game.h"

#define ROM_SIZE 0x00200000u /* rom_read.c's ROM area, seen at 0x0, 0x80000000 and 0xa0000000 */

static const f32 g_rom_zeros[2] = {0.0f, 0.0f};

void RomUv_MeshColor(u32 dst, u32 src)
{
    if (src < ROM_SIZE || src - 0x80000000u < ROM_SIZE || src - 0xa0000000u < ROM_SIZE) {
        src = (u32)(uintptr_t)g_rom_zeros;
    }
    fn_8c075224(dst, src);
}
