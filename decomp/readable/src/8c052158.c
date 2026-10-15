#include "game.h"

/* Fills the fog table for the PVR renderer and sets the fog density register from the fog density. */
void Fog_ComputeTable(FogSetup *fog, f32 value)
{
    s32 density_steps;

    if (g_renderMode == RENDER_MODE_PVR) {
        Lib_FogComputeTable((LibFogParams *)fog, value);
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        density_steps = sh4_ftrc(fog->density * FOG_DENSITY_SCALE);
        fog->density_reg = FOG_DENSITY_REG_BASE - (u32)density_steps;
    }
}
