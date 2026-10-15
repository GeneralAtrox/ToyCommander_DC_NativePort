#include "game.h"

/* Releases the object, then its texture. */
void TexturedObject_Release(TexturedObject *obj)
{
    Lib_ResCacheRelease((u32)(uintptr_t)obj->object);
    Texture_Release(obj->texture);
}
