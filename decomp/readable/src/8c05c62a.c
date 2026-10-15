#include "game.h"

/* Gets the cached material for a kind: a colour per kind, lit in colour0 and colour1, with no colour2 or alpha.
 * Falls back to the default material when the cache returns none. */
static ColorRgbF Material_KindColor(s32 kind)
{
    ColorRgbF color;

    color.r = 1.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    if (kind == 2) {
        color.g = 1.0f;
    } else if (kind == 1 || kind == 8) {
        color.g = 1.0f;
        color.b = 1.0f;
    } else if (kind == 5) {
        color.g = 0.0f;
        color.b = 1.0f;
    } else if (kind == 6) {
        color.r = 0.0f;
        color.g = 1.0f;
        color.b = 0.0f;
    } else if (kind == 9) {
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 1.0f;
    }
    return color;
}

void Material_AcquireForError(s32 error, Material **out)
{
    Material desc;
    Material *cached;

    Mem_Zero(&desc, sizeof(desc));
    desc.flags = MATERIAL_COLOR0 | MATERIAL_COLOR1;
    desc.color0 = Material_KindColor(error);
    desc.color1 = desc.color0;

    cached = (Material *)Lib_ResCacheAcquire(&desc);
    if (cached == NULL) {
        cached = &g_defaultMaterial;
    }
    *out = cached;
}
