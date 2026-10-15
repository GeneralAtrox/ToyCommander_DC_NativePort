#include "game.h"

/* Submits the alpha, no-depth header g_pvrHeaders[12]. */
void PvrHeader_SubmitAlphaNoDepth(void)
{
    PvrHeader_Submit(&g_pvrHeaders[12]);
}
