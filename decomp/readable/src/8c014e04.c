#include "game.h"

/* Sets the draw line width. Widths below 1.0 are clamped to 1.0, and the stored value is half the width. */
void Draw_SetLineWidth(f32 width)
{
    if (width < 1.0f) {
        width = 1.0f;
    }

    g_lineWidth = width * 0.5f;
}
