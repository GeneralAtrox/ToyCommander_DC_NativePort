#include "game.h"

/* Releases both sprite pools, then clears their pointers and counts. */
void SpritePools_Destroy(void)
{
    if (g_spritePoolA != NULL) {
        Mem_FreeAligned(g_spritePoolA);
    }
    g_spritePoolA = NULL;

    if (g_spritePoolB != NULL) {
        Mem_FreeAligned(g_spritePoolB);
    }
    g_spritePoolB = NULL;

    g_spritePoolCountA = 0;
    g_spritePoolCountB = 0;
}
