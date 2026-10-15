#include "game.h"

/* Textured Gouraud no-depth header, then switch it to alpha blending with the Z write disabled. */
void PvrHeader_InitTexturedAlphaGouraudNoDepth(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTexturedGouraudNoDepth(h, tex);

    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
    h->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
}
