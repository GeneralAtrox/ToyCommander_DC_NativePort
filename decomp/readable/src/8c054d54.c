#include "game.h"

/* Stores the four edges of the mouse rectangle in the global rect array. */
void Mouse_SetRect(f32 left, f32 top, f32 right, f32 bottom)
{
    g_mouseRect[0] = left;
    g_mouseRect[1] = top;
    g_mouseRect[2] = right;
    g_mouseRect[3] = bottom;
}
