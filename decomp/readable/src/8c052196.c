#include "game.h"

/* Sets the default fog: marks every mesh header as fog-none, and, in PVR render mode, sends the default fog's
 * table, table colour and density to the hardware. Clears the current fog. */
void Fog_ApplyDefault(void)
{
    s32 i;

    for (i = 0; i < MESH_HEADER_COUNT; i++) {
        g_meshHeaders[i].tsp = (g_meshHeaders[i].tsp & ~PVR_TSP_FOG_MASK) | PVR_TSP_FOG_NONE;
    }

    if (g_renderMode == RENDER_MODE_PVR) {
        kmSetFogTable(g_defaultFog.table);
    }

    if (g_renderMode == RENDER_MODE_PVR) {
        kmSetFogTableColor(0, 0, 0, 0, g_defaultFog.color);
    }

    if (g_renderMode == RENDER_MODE_PVR) {
        kmSetFogDensity(g_defaultFog.density_reg);
    }

    g_currentFog = NULL;
}
