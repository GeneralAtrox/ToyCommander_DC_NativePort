#include "game.h"

/* Pushes the current directory onto g_dirStack. The stack is created on the first push; when it already
 * exists, nothing is pushed. Returns the push result, or 0 when there is nothing to push. */
s32 Fs_PushDir(void)
{
    char path[256];
    s32 have_path;

    if (g_fsUseGdrom == 0) {
        have_path = Lib_HostGetCwd(path, (s32)sizeof(path)) != 0;
    } else {
        have_path = Fs_GetCurrentDir(path, (s32)sizeof(path)) != NULL;
    }
    if (!have_path) {
        return 0;
    }

    if (g_dirStack.data != NULL) {
        return 0;
    }
    if (Lib_DynArrayInit(&g_dirStack, 256, 5) == 0) {
        return 0;
    }
    return (s32)Lib_DynArrayPush(&g_dirStack, path);
}
