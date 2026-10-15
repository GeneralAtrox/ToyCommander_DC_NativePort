#include "game.h"

/* Closes a file opened by the stream back end; the handle is the LibStream record itself. */
void HqrFs_Close(FileHandle file)
{
    Lib_StreamClose((LibStream *)(uintptr_t)file);
}
