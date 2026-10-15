#include "game.h"

/* Submits the first global parameter header (the untextured, flat-shaded one) to the TA. */
void Draw_BeginFlat(void)
{
    PvrPolyHeader *header = &g_pvrHeaders[0];

    PvrHeader_Submit(header);
}
