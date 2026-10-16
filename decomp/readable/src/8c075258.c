#include "game.h"

/* Sets the background colour, rebuilds the background strip context and recolours the background vertices. */
void Lib_GfxResetWithBgColor(u32 argb)
{
    u32 *strip = g_libBgStripContext;
    f32 *stripFloats = (f32 *)g_libBgStripContext;
    u32 i;

    g_libBgColor = argb;

    strip[0] = 0x03f3ffffu;
    strip[1] = 0u;
    strip[2] = 0u;
    strip[3] = 0u;
    strip[4] = 0u;
    strip[5] = 7u;
    strip[6] = 0u;
    strip[7] = 0u;
    strip[8] = 1u;
    strip[9] = 0u;
    strip[10] = 0u;
    strip[11] = 8u;
    strip[12] = 6u;
    strip[13] = 0u;
    strip[14] = 0u;
    strip[15] = 2u;
    strip[16] = 0u;
    strip[17] = 0u;
    strip[18] = 0u;
    strip[19] = 0u;
    strip[20] = 0u;
    strip[21] = 0u;
    strip[22] = 0u;
    strip[23] = 4u;
    strip[24] = 3u;
    strip[25] = 0u;
    strip[26] = 0u;
    strip[27] = 0u;
    stripFloats[28] = 1.0f;
    stripFloats[29] = 1.0f;
    stripFloats[30] = 1.0f;
    stripFloats[31] = 1.0f;
    stripFloats[32] = 1.0f;
    stripFloats[33] = 0.0f;
    stripFloats[34] = 0.0f;
    stripFloats[35] = 0.0f;
    strip[40] = 0u;
    strip[45] = 0u;
    strip[46] = 0u;
    strip[47] = 0u;

    (void)Km_StripContextPrepare(strip);
    (void)Km_StripContextCommit(strip);

    for (i = 0; i < 3; i++) {
        g_libBgVerts[i].argb = argb;
    }

    (void)Km_SetBackgroundPlane(&g_libBgPlane, 0);
}
