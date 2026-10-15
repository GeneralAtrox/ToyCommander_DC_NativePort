#include "game.h"

/* Matches a pool key against a name (flag clear) or an id (flag set). Returns 0 on match, -1 otherwise. */
s32 TextureKey_Compare(const TextureKey *key, u32 name_or_id)
{
    u32 key_has_name;

    key_has_name = (key->by_id.zero != 0);

    if (g_texImageInMemory == 0) {
        if (!key_has_name) {
            return -1;
        }
        return Str_CompareNoCase(key->name, (const char *)(uintptr_t)name_or_id);
    }

    if (key_has_name) {
        return -1;
    }
    if (key->by_id.id == name_or_id) {
        return 0;
    }
    return -1;
}
