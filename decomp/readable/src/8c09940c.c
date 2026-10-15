#include "game.h"

/* Swaps the reader's word at +0x10 for value and returns the previous word. */
u32 Lib_MovieReaderSetParam(void *reader, u32 value)
{
    u32 *param = (u32 *)((u8 *)reader + 0x10);
    u32 old = *param;

    *param = value;
    return old;
}
