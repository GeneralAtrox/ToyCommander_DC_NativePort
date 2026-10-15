#include "game.h"

/* Textured header that ignores depth (always passes the depth test) and samples the texture unfiltered. */
void PvrHeader_InitTexturedNoDepth(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTextured(h, tex);
    h->isp = (h->isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
    h->tsp &= ~PVR_TSP_FILTER_MASK;
}
