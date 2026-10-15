#include "game.h"

/* Pops the most recent directory off g_dirStack and changes into it.
 * Returns 0 when the stack is empty. */
s32 Fs_PopDir(void)
{
    u8 path[256];

    if (Lib_DynArrayPop(&g_dirStack, path) != 0) {
        return Fs_ChangeDir((const char *)path);
    }
    return 0;
}
