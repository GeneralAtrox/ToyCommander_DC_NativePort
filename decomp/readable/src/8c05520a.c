#include "game.h"

/* Starts h from the alpha template with depth test always and Z writes off. */
void PvrHeader_InitAlphaNoDepth(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;

    h->isp |= PVR_ISP_DEPTH_ALWAYS;
    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
}
