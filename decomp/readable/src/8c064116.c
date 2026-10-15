#include "game.h"

/* Counts the sprite slots of pool A that are active (positive) and sums them; counts the slots of pool B
 * that are in use. The A results are stored before pool B is scanned. Returns the pool B count. */
s32 SpritePools_Count(s32 *active_a, s32 *sum_a)
{
    s32 slot_count_a;
    SpriteSlotA *slots_a;
    u32 active_count_a;
    u32 active_sum_a;
    s32 i;
    s32 slot_count_b;
    SpriteSlotB *slots_b;
    u32 used_count_b;

    slot_count_a = g_spritePoolCountA;
    slots_a = g_spritePoolA;
    active_count_a = 0;
    active_sum_a = 0;
    for (i = 0; i < slot_count_a; i++) {
        s32 active = (s32)slots_a[i].active;

        if (active > 0) {
            active_count_a += 1;
            active_sum_a += (u32)active;
        }
    }

    *active_a = (s32)active_count_a;
    *sum_a = (s32)active_sum_a;

    slot_count_b = g_spritePoolCountB;
    slots_b = g_spritePoolB;
    used_count_b = 0;
    for (i = 0; i < slot_count_b; i++) {
        if (slots_b[i].active != 0) {
            used_count_b += 1;
        }
    }

    return (s32)used_count_b;
}
