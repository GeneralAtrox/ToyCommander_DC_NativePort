#include "game.h"

/* Fills a texture pool key: copies the name when the S05 flag is clear, otherwise stores {0, id}. */
void TextureKey_Set(TextureKey *key, u32 name_or_id)
{
    if (g_texImageInMemory == 0) {
        Shc_StrCpyUnaligned((char *)key, (const char *)(uintptr_t)name_or_id, (u32)(uintptr_t)key);
    } else {
        key->by_id.zero = 0;
        key->by_id.id = name_or_id;
    }
}
