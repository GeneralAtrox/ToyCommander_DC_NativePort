#include "game.h"

/* Textured polygon header with alpha blending and Gouraud shading: the textured base header,
 * then Gouraud on, Z-write off, alpha on and texture alpha ignored off. */
void PvrHeader_InitTexturedAlphaGouraud(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTextured(h, tex);
    h->pcw |= PVR_PCW_GOURAUD;
    h->isp |= PVR_ISP_ZWRITE_DISABLE;
    h->tsp |= PVR_TSP_USE_ALPHA;
    h->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
}
