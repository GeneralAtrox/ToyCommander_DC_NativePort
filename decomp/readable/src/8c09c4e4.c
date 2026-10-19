#include "game.h"

/* Destroys an object: frees its two owned buffers, then the object itself. */
u32 fn_8c09c4e4(s32 param_1)
{
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;
    u32 second_buffer = *(u32 *)(object + 0x10b0);
    u32 first_buffer;

    Mem_Free((void *)(uintptr_t)second_buffer);
    first_buffer = *(u32 *)(object + 0x10a0);
    Mem_Free((void *)(uintptr_t)first_buffer);
    Mem_Free(object);
    return 0;
}
