#include "game.h"

/* Closes a file opened by File_Open; the back end's close does the rest. */
void Fs_Close(FileHandle file)
{
    gdFsClose((GDFS)(uintptr_t)file);
}
