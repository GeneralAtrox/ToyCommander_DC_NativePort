#include "game.h"

/* Patches the literal pool of the per-channel movie step runner (Lib_MovieRunSteps): the state-block offsets it
 * loads with mov.w (0x0e1c, 0x0e18, 0x0dd4, 0x02a4 in the image) become 0x0dbc, 0x0db8, 0x0db4 and 0x02a4. */
void Lib_MoviePatchStepOffsets(void)
{
    u16 *offsets = g_movieStepPoolOffsets;

    offsets[0] = 0x0dbc;
    offsets[1] = 0x0db8;
    offsets[2] = 0x0db4;
    offsets[3] = 0x02a4;
}
