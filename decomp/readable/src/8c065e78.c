#include "game.h"

/* A little-endian 32-bit word of the file. */
static u32 Effect_ReadWord(const u8 *p)
{
    return *(const u32 *)(const void *)p;
}

/* Walks the chunks from cur to end. FXDF is copied into a new block (*out_def, its size to *out_size); TEXS and
 * BDYS give the texture and model id lists; TOOL ends the walk. Returns 0 on a bad chunk or a failed allocation. */
static s32 Effect_ReadChunks(const u8 *cur, const u8 *end, u32 *out_size, EffectDef **out_def,
                             StrList *tex_names, StrList *model_names)
{
    u32 tag;
    u32 size;
    s32 is_last = 0;

    while (cur < end && !is_last) {
        tag = Effect_ReadWord(cur);
        cur += 4;
        size = Effect_ReadWord(cur);
        cur += 4;

        if (tag == 0x54445846u) {
            return 0;
        } else if (tag == 0x46445846u) {
            *out_def = (EffectDef *)Mem_AllocAligned(size);
            if (*out_def == NULL) {
                return 0;
            }
            Mem_Copy(*out_def, cur, size);
            if (out_size != NULL) {
                *out_size = size;
            }
        } else if (tag == 0x53584554u) {
            tex_names->size = (s32)Effect_ReadWord(cur);
            tex_names->data = (const char *)(cur + 4);
        } else if (tag == 0x53524556u) {
            if ((s32)Effect_ReadWord(cur) < EFFECT_VERSION_MIN) {
                return 0;
            }
        } else if (tag == 0x53594442u) {
            model_names->size = (s32)Effect_ReadWord(cur);
            model_names->data = (const char *)(cur + 4);
        } else if (tag == 0x4c4f4f54u) {
            is_last = 1;
        }

        cur += size;
    }
    return 1;
}

/* Loads the effect file called name (with the .FXB extension) and resolves its texture and model ids. Returns the
 * definition, or NULL when the file is missing or bad. *out_size receives the size of the definition chunk. */
EffectDef *Effect_LoadFile(const char *name, u32 *out_size)
{
    char path[256];
    StrList tex_names;
    StrList model_names;
    EffectDef *def = NULL;
    u8 *file;
    s32 ok;

    tex_names.data = NULL;
    tex_names.size = 0;
    model_names.data = NULL;
    model_names.size = 0;

    Shc_StrCpyUnaligned(path, name, (u32)(uintptr_t)name);
    Path_SetExt(path, g_strFxbExt);
    file = (u8 *)File_LoadMalloc(path);
    if (file == NULL) {
        return NULL;
    }

    ok = Effect_ReadChunks(file, file + g_fileLoadSize, out_size, &def, &tex_names, &model_names);
    if (ok) {
        ok = Effect_ResolveRefs(def, (RefResolveFn)Texture_LoadFromList, &tex_names,
                                (RefResolveFn)Model_LoadFromList, &model_names,
                                (RefErrorFn)AssetList_ReleaseN);
    }
    if (!ok) {
        if (def != NULL) {
            Mem_FreeAligned(def);
        }
        Mem_FreeAligned(file);
        return NULL;
    }

    Mem_FreeAligned(file);
    return def;
}
