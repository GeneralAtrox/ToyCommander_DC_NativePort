#include "game.h"

/* Draws the mouse cursor sprite at the mouse position while the cursor is
 * shown and not hidden. */
void Mouse_DrawCursor(void)
{
    f32 depth;

    if (g_mouseCursorOn == 0) {
        return;
    }
    if (g_mouseCursorHidden != 0) {
        return;
    }

    depth = 0.9999999f;
    Lib_SpriteDrawAt((LibSprite *)&g_curStripHead, g_mouseX, g_mouseY, depth);
}
