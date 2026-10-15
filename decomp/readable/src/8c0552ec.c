#include "game.h"

/* Textured alpha header with no depth: start from the textured no-depth header, then turn on
   alpha blending, stop ignoring the texture's alpha, and disable Z writes. */
void PvrHeader_InitTexturedAlphaNoDepth(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTexturedNoDepth(h, tex);

    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
    h->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
}
