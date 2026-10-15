#include "game.h"

/* Sets the packed fog colour of fog setup `index` and rebuilds it through Fog_Apply.
 * Returns 0 when index is not a valid fog setup. */
s32 Fog_Select(s32 index, const ColorRgbF *color)
{
    FogSetup *setup;

    if (index < 0 || index >= FOG_SETUP_COUNT) {
        return 0;
    }

    setup = &g_fogSetups[index];
    setup->color = Color_PackRgb(color);
    Fog_Apply(setup);
    return 1;
}
