#include "game.h"

/* Stores the mouse position and clears the mouse move deltas.
   The last-position copy is only updated when not in full-screen mode. */
void Mouse_SetPos(f32 x, f32 y)
{
    g_mouseX = x;
    g_mouseY = y;
    g_mouseMoveX = 0.0f;
    g_mouseMoveY = 0.0f;
    if (g_displayFullScreen == 0) {
        g_mouseLastX = x;
        g_mouseLastY = y;
    }
}
