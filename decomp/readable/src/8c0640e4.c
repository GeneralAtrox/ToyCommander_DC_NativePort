#include "game.h"

/* Marks every slot in both sprite pools as inactive. */
void SpritePools_Reset(void)
{
    s32 countA;
    s32 countB;
    SpriteSlotA *slotA;
    SpriteSlotB *slotB;
    s32 i;

    countA = g_spritePoolCountA;
    slotA = g_spritePoolA;
    slotB = g_spritePoolB;
    for (i = 0; i < countA; i++) {
        slotA[i].active = 0;
    }

    countB = g_spritePoolCountB;
    for (i = 0; i < countB; i++) {
        slotB[i].active = 0;
    }
}
