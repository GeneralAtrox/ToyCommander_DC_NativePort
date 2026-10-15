#include "game.h"

/* Sets the border colour for a state value: red for 2, green for 3, otherwise pale yellow. */
void Debug_SetBorderColorForState(const s32 *state)
{
    u32 color;

    if (*state == 2) {
        color = BORDER_COLOR_STATE_2;
    } else if (*state == 3) {
        color = BORDER_COLOR_STATE_3;
    } else {
        color = BORDER_COLOR_OTHER;
    }
    Gfx_SetBorderColor(color);
}
