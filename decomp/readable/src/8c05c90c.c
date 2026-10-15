#include "game.h"

/* Returns the cached model for name, or NULL after recording a bad-argument error. */
Mesh *Model_Acquire(const char *name, u32 arg)
{
    if (name != 0 && name[0] != '\0') {
        return (Mesh *)(uintptr_t)Lib_CacheAcquire(&g_modelCache, (u32)(uintptr_t)name, arg);
    }

    g_fileError = FILE_ERR_BAD_ARGUMENTS;
    sprintf(g_fileErrorText, g_strObjBadArguments, g_strObjLoadMallocName, arg);
    return 0;
}
