#include "game.h"

/* Builds the 16 standard polygon headers: plain, Gouraud, textured and alpha variants, each with and
 * without the depth test. */
void PvrHeaders_InitAll(void)
{
    g_pvrHeaders[0] = g_pvrHeaderTemplate;
    g_pvrHeaders[4] = g_pvrHeaderTemplate;
    g_pvrHeaders[4].isp = (g_pvrHeaders[4].isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
    g_pvrHeaders[1] = g_pvrHeaderTemplate;
    g_pvrHeaders[1].pcw |= PVR_PCW_GOURAUD;
    g_pvrHeaders[5] = g_pvrHeaderTemplate;
    g_pvrHeaders[5].pcw |= PVR_PCW_GOURAUD;
    g_pvrHeaders[5].isp = (g_pvrHeaders[5].isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;

    PvrHeader_InitTextured(&g_pvrHeaders[2], 0);
    PvrHeader_InitTextured(&g_pvrHeaders[3], 0);
    g_pvrHeaders[3].pcw |= PVR_PCW_GOURAUD;
    PvrHeader_InitTexturedNoDepth(&g_pvrHeaders[6], 0);
    PvrHeader_InitTexturedGouraudNoDepth(&g_pvrHeaders[7], 0);
    PvrHeader_InitAlpha(&g_pvrHeaders[8]);
    PvrHeader_InitAlphaNoDepth(&g_pvrHeaders[12]);
    PvrHeader_InitAlphaGouraud(&g_pvrHeaders[9]);
    PvrHeader_InitAlphaGouraudNoDepth(&g_pvrHeaders[13]);
    PvrHeader_InitTexturedAlpha(&g_pvrHeaders[10], 0);
    PvrHeader_InitTexturedAlphaGouraud(&g_pvrHeaders[11], 0);
    PvrHeader_InitTexturedAlphaNoDepth(&g_pvrHeaders[14], 0);
    PvrHeader_InitTexturedAlphaGouraudNoDepth(&g_pvrHeaders[15], 0);
}
