#include "game.h"

/* Writes the two textured light colours: out[0] is black (no diffuse light), out[LIB_LIGHT_OUT_BASE] is white. */
void Lib_MeshLightTexFlat(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    ColorRgbF *white;

    (void)pos;
    (void)normal;

    white = out + LIB_LIGHT_OUT_BASE;
    white->r = 1.0f;
    white->g = 1.0f;
    white->b = 1.0f;

    out->r = 0.0f;
    out->g = 0.0f;
    out->b = 0.0f;
}
