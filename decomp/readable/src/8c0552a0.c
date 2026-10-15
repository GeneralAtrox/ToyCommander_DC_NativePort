#include "game.h"

/* Translucent textured header: no Z write, alpha blended, texture alpha channel used. */
void PvrHeader_InitTexturedAlpha(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTextured(h, tex);

    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
    h->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
}
