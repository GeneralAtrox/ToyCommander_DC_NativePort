#include "game.h"

/* Releases the resources an object owns: the handle at 0x6c (released by fn_8c097180 and cleared) and the two
 * heap buffers at 0xac and 0xb0. A NULL object is ignored. */
void fn_8c08ed42(s32 param_1)
{
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;
    u32 handle;
    void *buffer_a;
    void *buffer_b;

    if (object == NULL) {
        return;
    }

    handle = *(u32 *)(object + 0x6c);
    if (handle != 0) {
        fn_8c097180(handle);
        *(u32 *)(object + 0x6c) = 0;
    }

    buffer_a = *(void **)(object + 0xac);
    if (buffer_a != NULL) {
        Mem_Free(buffer_a);
    }

    buffer_b = *(void **)(object + 0xb0);
    if (buffer_b != NULL) {
        Mem_Free(buffer_b);
    }
}
