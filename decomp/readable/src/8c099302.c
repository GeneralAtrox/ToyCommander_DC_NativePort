#include "game.h"

/* Returns the stream's info pointer (the word at offset 4 of the stream object). */
void *Sdk_MovieStreamGetInfo(void *stream)
{
    u32 info = *(u32 *)((u8 *)stream + 4);

    return (void *)(uintptr_t)info;
}
