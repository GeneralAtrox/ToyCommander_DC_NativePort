#include "game.h"

/* Releases every movie decoder (0x68 bytes each), frees the decoder table and clears its pointer.
 * The table pointer and the decoder count are the two words at g_screenReadPixelFn + 0xd6c / 0xd70. */
void Sdk_MovieDecoderShutdown(void)
{
    u8 **decoders = (u8 **)((u8 *)&g_screenReadPixelFn + 0xd6c);
    s32 *count = (s32 *)((u8 *)&g_screenReadPixelFn + 0xd70);
    s32 i;

    if (*decoders != NULL) {
        for (i = 0; i < *count; i++) {
            Sdk_MovieDecodeRelease(*decoders + i * 0x68);
        }
        Mem_Free(*decoders);
    }
    *decoders = NULL;
}
