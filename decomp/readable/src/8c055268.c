#include "game.h"

/* Starts the header from the shared template, then makes it a Gouraud-shaded,
   alpha-blended polygon that always passes the depth test and never writes depth. */
void PvrHeader_InitAlphaGouraudNoDepth(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;

    h->pcw |= PVR_PCW_GOURAUD;
    h->isp = (h->isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
}
