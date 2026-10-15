#include "game.h"

/* Resets a polygon header to the default global parameters. */
void PvrHeader_Init(PvrPolyHeader *h)
{
    *h = g_pvrHeaderTemplate;
}
