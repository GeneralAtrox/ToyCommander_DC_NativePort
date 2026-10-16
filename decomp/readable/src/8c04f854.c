#include "game.h"

/* Closes a host file. The standard stream slots 0..3 are only flags and are
   cleared here; any other handle is passed on to the host library. */
s32 HostFile_Close(FileHandle file)
{
    if (file >= 0 && file <= 3) {
        g_hostStdStreamOpen[file] = 0;
        return 0;
    }
    return Lib_HostClose(file);
}
