#include "game.h"

/* Loads the texture named by entry `index` of `names`. The special indices return the current
 * texture (-2) or no texture (-1). */
SpriteTexture *Texture_LoadFromList(s32 index, const StrList *names)
{
    const char *name;

    if (index == (s32)TEXTURE_ID_CURRENT) {
        return g_currentTexture;
    }
    if (index == (s32)TEXTURE_ID_NONE) {
        return 0;
    }

    name = StrList_Get(names->data, names->size, index);
    return Texture_Load(name, 0);
}
