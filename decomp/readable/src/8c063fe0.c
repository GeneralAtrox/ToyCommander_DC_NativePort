#include "game.h"

/* Allocates and clears both sprite pools (and the shared quad and UV buffers on first use).
 * Returns the bytes used by the pools, or 0 if an allocation fails. */
s32 SpritePools_Create(s32 count_a, s32 count_b)
{
    g_spritePoolCountA = 0;
    g_spritePoolCountB = 0;

    g_spritePoolA = Mem_AllocAligned((u32)count_a * (u32)sizeof(SpriteSlotA));
    if (g_spritePoolA == 0) {
        return 0;
    }
    g_spritePoolB = Mem_AllocAligned((u32)count_b * (u32)sizeof(SpriteSlotB));
    if (g_spritePoolB == 0) {
        return 0;
    }

    g_spritePoolCountA = count_a;
    g_spritePoolCountB = count_b;
    Mem_Zero(g_spritePoolA, (u32)g_spritePoolCountA * (u32)sizeof(SpriteSlotA));
    Mem_Zero(g_spritePoolB, (u32)g_spritePoolCountB * (u32)sizeof(SpriteSlotB));

    if (g_spriteQuad == 0) {
        g_spriteQuad = Mem_AllocAligned32((u32)(4 * sizeof(Vec2)));
        if (g_spriteQuad == 0) {
            return 0;
        }
    }
    if (g_spriteUvRect == 0) {
        g_spriteUvRect = Mem_AllocAligned32((u32)sizeof(UvRect));
        if (g_spriteUvRect == 0) {
            return 0;
        }
    }

    return (s32)((u32)g_spritePoolCountA * (u32)sizeof(SpriteSlotA)
        + (u32)g_spritePoolCountB * (u32)sizeof(SpriteSlotB));
}
