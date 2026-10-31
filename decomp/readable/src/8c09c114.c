#include "game.h"

/* Initialises a stream context: runs setup, records the produced size,
 * advances the write offset by it and caches a lookup result. */
u32 Stream_InitContext(void *stream)
{
    s32 param_1 = (s32)(uintptr_t)stream;
    u8 *ctx = (u8 *)(uintptr_t)(u32)param_1;
    u32 size;

    Stream_ExpectTag(param_1, (s32)0xa0000106u);

    size = (u32)Lib_MovieReadBigEndianU32(param_1);
    *(u32 *)(ctx + 0x10a8) = size;
    *(u32 *)(ctx + 0x1100) = *(u32 *)(ctx + 0x1044);
    *(u32 *)(ctx + 0x1044) += size;

    *(u32 *)(ctx + 0x10f8) = Lib_RandomAdvance(*(u32 *)(ctx + 0x10a8), 3);
    return 0;
}
