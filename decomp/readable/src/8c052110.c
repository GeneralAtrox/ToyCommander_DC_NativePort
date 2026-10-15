#include "game.h"

/* Stores the fog setup. In hardware (PVR) render mode it also builds the fog table and the density register. */
void Fog_Set(FogSetup *fog, u32 enabled, u32 color, f32 value_14, f32 value_18, f32 value_08)
{
    fog->enabled = enabled;
    fog->color = color;
    fog->value_08 = value_08;
    fog->value_14 = value_14;
    fog->value_18 = value_18;

    if (g_renderMode == RENDER_MODE_PVR) {
        Lib_FogComputeTable((LibFogParams *)fog, value_14);
    }

    if (g_renderMode == RENDER_MODE_PVR) {
        fog->density_reg = FOG_DENSITY_REG_BASE - (u32)sh4_ftrc(fog->density * FOG_DENSITY_SCALE);
    }
}
