#include "game.h"

/* Low-level open for the C runtime. The standard stream names (stdin, stdout,
 * stderr) are matched first and record their open mode in g_hostStdStreamOpen;
 * any other name is handed to the debug host's open. */
s32 Lib_LowOpen(const char *name, s32 mode)
{
    u32 frameName;
    u32 frameMode;
    s32 found;

    frameName = (u32)(uintptr_t)name;
    frameMode = (u32)mode;

    found = fn_8c06efc4((u32)(uintptr_t)name, (u32)(uintptr_t)g_strStdin);
    if (found == 0) {
        if ((mode & 1) != 0) {
            g_hostStdStreamOpen[0] = (u8)mode;
            return 0;
        }
        return -1;
    }

    found = fn_8c06efc4((u32)(uintptr_t)name, (u32)(uintptr_t)g_strStdout);
    if (found == 0) {
        if ((mode & 2) != 0) {
            g_hostStdStreamOpen[1] = (u8)mode;
            return 1;
        }
        return -1;
    }

    found = fn_8c06efc4((u32)(uintptr_t)name, (u32)(uintptr_t)g_strStderr);
    if (found == 0) {
        if ((mode & 2) != 0) {
            g_hostStdStreamOpen[2] = (u8)mode;
            return 2;
        }
        return -1;
    }

    /* Tail call: the open result is whatever fn_8c06ede8 leaves in r0. */
    return ((s32 (*)(u32, u32))fn_8c06ede8)((u32)(uintptr_t)name, (u32)mode);
}
