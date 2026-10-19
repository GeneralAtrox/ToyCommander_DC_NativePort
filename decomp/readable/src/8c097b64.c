#include "game.h"

/* Starts the movie decoder: resets the decoder state, records the mode and allocates its
 * 0x68-byte work area (mode entries). Returns -4 when the allocation fails, else 0. */
s32 Sdk_MovieDecoderStart(s32 mode)
{
    void *work;

    fn_8c08df64();

    /* Unnamed globals placed after g_libGripIconPvr and g_screenReadPixelFn. */
    *(u32 *)((u8 *)g_libGripIconPvr + 0x278) = fn_8c09acc0();

    (void)fn_8c06df20(0, 0, 0);

    *(s32 *)((u8 *)&g_screenReadPixelFn + 0xd70) = mode;
    work = Mem_Calloc(mode, 0x68, 0);
    *(void **)((u8 *)&g_screenReadPixelFn + 0xd6c) = work;

    if (work == NULL) {
        return -4;
    }

    (void)fn_8c09c5e6();
    return 0;
}
