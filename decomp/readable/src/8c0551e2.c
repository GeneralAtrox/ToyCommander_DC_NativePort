#include "game.h"

/* Starts an alpha-blended header from the template, with depth writes off and alpha blending on. */
void PvrHeader_InitAlpha(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;
    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
}
