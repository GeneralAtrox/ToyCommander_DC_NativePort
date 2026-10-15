#include "game.h"

/* Start from the shared template header, then turn on Gouraud shading in its parameter control word. */
void PvrHeader_InitGouraud(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;
    h->pcw |= PVR_PCW_GOURAUD;
}
