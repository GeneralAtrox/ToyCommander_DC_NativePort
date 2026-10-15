#include "game.h"

/* Sets out's UV rectangle from the texture size. A null texture is ignored. */
void SpriteUv_FromTexture(SpriteUv *out, SpriteTexture *tex)
{
    if (tex == 0) {
        return;
    }
    SpriteUv_Set(tex->width, tex->height, out);
}
