/* BROKEN CONTROL: the helper gets 0xb02 in r1 instead of 0xb01. */
#include "game.h"

void fn_8c014e6c(u32 param_1, s32 param_2, s32 param_3, u32 param_r7)
{
    u32 *words = (u32 *)(uintptr_t)param_1;
    u8 *bytes = (u8 *)(uintptr_t)param_1;
    int i;

    for (i = 0; i < 4; i++) {
        words[i] = g_template[i];
    }
    bytes[0] &= 0xfb;
    (void)fn_8c067c2c(param_r7, 0xb02u, param_1 + 8u);
    bytes[0xa] = (u8)(param_2 != 0 ? (bytes[0xa] | 0x4) : (bytes[0xa] & 0xfb));
    bytes[0xa] = (u8)(param_3 != 0 ? (bytes[0xa] | 0x2) : (bytes[0xa] & 0xfd));
    bytes[7] = (u8)((bytes[7] & 0xe7) | 0x8);
}
