#include "game.h"

/* Writes the default poly header (g_pvrHeaderTemplate) to dst, with the depth test set to "always". */
void PvrHeader_InitNoDepth(PvrPolyHeader *h)
{
    PvrPolyHeader *header = h;

    *header = g_pvrHeaderTemplate;
    header->isp = (header->isp & ~PVR_ISP_DEPTH_MASK) | PVR_ISP_DEPTH_ALWAYS;
}
