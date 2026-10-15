#include "game.h"

/* Textured header with Gouraud shading, depth test set to always, and the texture filter bits cleared. */
void PvrHeader_InitTexturedGouraudNoDepth(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTextured(h, tex);

    h->pcw |= PVR_PCW_GOURAUD;
    h->isp = (h->isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
    h->tsp &= ~PVR_TSP_FILTER_MASK;
}
