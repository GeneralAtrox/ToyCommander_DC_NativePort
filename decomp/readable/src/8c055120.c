#include "game.h"

/* Copies the Gouraud no-depth header template into h, turns on Gouraud shading and sets the depth test to always. */
void PvrHeader_InitGouraudNoDepth(PvrPolyHeader *h)
{
    h->pcw = g_pvrHeaderTemplate.pcw;
    h->isp = g_pvrHeaderTemplate.isp;
    h->tsp = g_pvrHeaderTemplate.tsp;
    h->texture = g_pvrHeaderTemplate.texture;

    h->pcw |= PVR_PCW_GOURAUD;
    h->isp = (h->isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
}
