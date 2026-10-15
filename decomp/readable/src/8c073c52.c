#include "game.h"

/* Loads the texture of each record that names one in the TEXS list, then moves its UVs by one texel. */
static void sprite_list_load_textures(LibSpriteList *out, const char *names, s32 nameCount)
{
    LibSpriteRecord *records;
    s32 count;
    s32 i;

    count = out->count;
    records = out->records;
    for (i = 0; i < count; i++) {
        LibSpriteRecord *rec = &records[i];
        const char *name;
        SpriteTexture *texture;
        SpriteUv uv;

        if (rec->tex.index == LIB_SPRITE_NO_TEXTURE) {
            continue;
        }
        name = Lib_StrListGet(names, nameCount, rec->tex.index);
        texture = Texture_Load(name, 0);
        rec->tex.texture = texture;
        if (texture == NULL) {
            continue;
        }
        SpriteUv_FromTexture(&uv, texture);
        rec->uv.u0 = rec->uv.u0 + uv.inv_width;
        rec->uv.u1 = rec->uv.u1 + uv.inv_width;
        rec->uv.v0 = rec->uv.v0 + uv.inv_height;
        rec->uv.v1 = rec->uv.v1 + uv.inv_height;
    }
}

/* Loads a sprite list file into *out. Returns 0 when the file or the record buffer cannot be loaded, else 1. */
s32 Lib_SpriteListLoad(LibSpriteList *out, const char *path)
{
    u8 *file;
    const u8 *cur;
    const u8 *end;
    const char *texNames;
    s32 texNameCount;
    s32 i;

    file = File_LoadMalloc(path);
    if (file == NULL) {
        return 0;
    }

    texNames = NULL;
    texNameCount = 0;
    end = file + g_fileLoadSize;
    cur = file;
    while (cur < end) {
        u32 tag = *(const u32 *)cur;
        u32 size = *(const u32 *)(cur + 4);
        const u8 *data = cur + 8;

        if (tag == LIB_SPRITE_CHUNK_SPRS) {
            s32 count = *(const s32 *)data;
            const LibSpriteRecord *src = (const LibSpriteRecord *)(data + 4);

            out->count = count;
            out->records = Mem_AllocAligned((u32)count * 28u);
            if (out->records == NULL) {
                Mem_FreeAligned(file);
                return 0;
            }
            for (i = 0; i < count; i++) {
                out->records[i] = src[i];
            }
        } else if (tag == LIB_SPRITE_CHUNK_TEXS) {
            texNameCount = *(const s32 *)data;
            texNames = (const char *)(data + 4);
        }
        cur = data + size;
    }

    if (texNames != NULL) {
        sprite_list_load_textures(out, texNames, texNameCount);
    } else {
        for (i = 0; i < out->count; i++) {
            out->records[i].tex.texture = NULL;
        }
    }

    Mem_FreeAligned(file);
    return 1;
}
