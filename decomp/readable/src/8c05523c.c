#include "game.h"

/* Resets h to the alpha template, then turns on Gouraud shading, Z-write disable and alpha blending. */
void PvrHeader_InitAlphaGouraud(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;
    h->pcw |= PVR_PCW_GOURAUD;
    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
}
