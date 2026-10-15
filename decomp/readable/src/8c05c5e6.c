#include "game.h"

/* Takes one reference on the object and, if it holds a texture, one on the texture too. */
void TexturedObject_AddRef(TexturedObject *obj)
{
    SpriteTexture *texture;

    Lib_ResCacheAddRef((s32)(uintptr_t)obj->object);
    texture = obj->texture;
    if (texture != NULL) {
        TexturePool_AddRef((s32)(uintptr_t)texture);
    }
}
