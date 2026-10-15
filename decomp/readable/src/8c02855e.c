#include "game.h"

/* Submits the flat-alpha header (g_pvrHeaders[8]) to the PVR display list. */
void Draw_BeginFlatAlpha(void)
{
    PvrHeader_Submit(&g_pvrHeaders[8]);
}
