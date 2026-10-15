#include "game.h"

/* Submits the flat, no-depth polygon header to the TA. */
void PvrHeader_SubmitFlatNoDepth(void)
{
    PvrPolyHeader *header = &g_pvrHeaders[PVR_HEADER_NO_DEPTH];

    PvrHeader_Submit(header);
}
