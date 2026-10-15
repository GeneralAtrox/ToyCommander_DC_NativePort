#include "game.h"

/* Closes a host file handle. The standard stream slots 0..3 are only flagged
 * closed here; any other handle is passed to the host library, and the value
 * the host call leaves in the return register is passed back. */
s32 HostFile_Close(FileHandle file)
{
    if (file >= 0 && file <= 3) {
        g_hostStdStreamOpen[file] = 0;
        return 0;
    }
    return ((s32 (*)(s32))Lib_HostClose)(file);
}
