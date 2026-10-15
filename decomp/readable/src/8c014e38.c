#include "game.h"

/* Returns the texture's has_alpha flag. A NULL texture has no alpha. */
u32 Texture_HasAlpha(SpriteTexture *tex)
{
    if (tex == NULL) {
        return 0;
    }
    return tex->has_alpha;
}
