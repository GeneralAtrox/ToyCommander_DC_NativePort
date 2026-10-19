#include "game.h"

/* Returns the handle of a movie stream: stream->info (+0x04) -> decoder (+0x40) -> handle (+0x6c). */
void *Sdk_MovieStreamGetHandle(void *stream)
{
    u8 *info = *(u8 **)((u8 *)stream + 0x4);
    u8 *decoder = *(u8 **)(info + 0x40);

    return *(void **)(decoder + 0x6c);
}
