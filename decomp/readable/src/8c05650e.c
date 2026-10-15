#include "game.h"

/* Calls sh4_set_r(8) the way the callers do, then tests whether the file at path exists (size != 0). */
static s32 texture_file_exists(const char *path, u32 ext_reg)
{
    sh4_set_r(8, ext_reg);
    return File_GetSize(path) != 0;
}

/* Fills path with the first candidate file of the texture that exists, or the last candidate when none does.
 * With a PVR-capable build the .PVR file is tried first, in the search dir and then in the data dir's Images
 * folder; the plain name is tried last. */
static void find_texture_file(char *path, const char *name, u32 caller_reg)
{
    u32 ext_reg = caller_reg;

    if (g_textureTryPvr != 0) {
        ext_reg = (u32)(uintptr_t)g_strPvrExt;

        Shc_StrCpyUnaligned(path, name, 0);
        Path_SetExt(path, g_strPvrExt);
        if (texture_file_exists(path, ext_reg)) {
            return;
        }

        Shc_StrCpyUnaligned(path, g_textureSearchDir, 0);
        strcat(path, Path_GetBaseName(name));
        Path_SetExt(path, g_strPvrExt);
        if (texture_file_exists(path, ext_reg)) {
            return;
        }

        Shc_StrCpyUnaligned(path, g_dataRootDir, 0);
        strcat(path, g_strImagesDir);
        strcat(path, Path_GetBaseName(name));
        Path_SetExt(path, g_strPvrExt);
        if (texture_file_exists(path, ext_reg)) {
            return;
        }
    }

    Shc_StrCpyUnaligned(path, name, 0);
    if (texture_file_exists(path, ext_reg)) {
        return;
    }

    Shc_StrCpyUnaligned(path, g_textureSearchDir, 0);
    strcat(path, Path_GetFileName(name));
    if (texture_file_exists(path, ext_reg)) {
        return;
    }

    Shc_StrCpyUnaligned(path, g_dataRootDir, 0);
    strcat(path, g_strImagesDir);
    strcat(path, Path_GetFileName(name));
}

/* Returns the cached texture for name. When the textures are already in memory the name is the key; otherwise
 * the key is the file found for it. */
SpriteTexture *Texture_Load(const char *name, s32 mode)
{
    char path[PATH_MAX_LEN];
    u32 caller_reg = sh4_r(8);
    LibCache *cache = (LibCache *)g_texturePool;
    s32 entry;

    if (name == NULL) {
        return NULL;
    }
    if (name[0] == '\0') {
        return NULL;
    }
    if (g_texImageInMemory != 0) {
        entry = Lib_CacheAcquire(cache, (u32)(uintptr_t)name, (u32)mode);
        return (SpriteTexture *)(uintptr_t)(u32)entry;
    }

    find_texture_file(path, name, caller_reg);
    entry = Lib_CacheAcquire(cache, (u32)(uintptr_t)path, (u32)mode);
    sh4_set_r(8, caller_reg);
    return (SpriteTexture *)(uintptr_t)(u32)entry;
}
