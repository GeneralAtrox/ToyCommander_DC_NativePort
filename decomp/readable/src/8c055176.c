#include "game.h"

/* Textured polygon header with Gouraud shading: the textured init, then the Gouraud bit in the PCW. */
void PvrHeader_InitTexturedGouraud(PvrPolyHeader *h, SpriteTexture *tex)
{
    PvrHeader_InitTextured(h, tex);
    h->pcw |= PVR_PCW_GOURAUD;
}
