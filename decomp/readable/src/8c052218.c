#include "game.h"

/* Applies a fog setup. A null or disabled setup falls back to the default fog. Otherwise the table fog bits of
 * the mesh headers are cleared and, in PVR render mode, the table, colour and density go to the hardware. */
void Fog_Apply(const FogSetup *fog)
{
    s32 i;

    if (fog == NULL || fog->enabled == 0) {
        Fog_ApplyDefault();
        return;
    }
    for (i = 0; i < MESH_HEADER_COUNT; i++) {
        g_meshHeaders[i].tsp &= ~PVR_TSP_FOG_MASK;
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        kmSetFogTable(fog->table);
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        kmSetFogTableColor(0, 0, 0, 0, fog->color);
        if (g_renderMode == RENDER_MODE_PVR) {
            kmSetFogDensity(fog->density_reg);
        }
    }
    g_currentFog = fog;
}
