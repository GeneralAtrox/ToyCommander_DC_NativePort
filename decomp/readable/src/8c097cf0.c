#include "game.h"

/* Rounds the size at +0x54 of the record up to a 2 KB multiple, stores it at +0x58 and clears the word at +0x5c. */
void fn_8c097cf0(s32 param_1)
{
    u8 *record = (u8 *)(uintptr_t)(u32)param_1;
    u32 size = *(u32 *)(record + 0x54);

    *(u32 *)(record + 0x58) = (size + 0x7ffu) & ~0x7ffu;
    *(u32 *)(record + 0x5c) = 0;
}
