#include "game.h"

/* Creates the window list and top-window stacks on first use, pushes the current list and top
 * window onto them, then clears the window globals. */
void Lib_WindowStackPush(void)
{
    if (g_libWindowListStack.data == 0) {
        (void)Lib_DynArrayInit(&g_libWindowListStack, 4, 5);
    }
    (void)Lib_DynArrayPush(&g_libWindowListStack, &g_libWindowList);
    if (g_libWindowTopStack.data == 0) {
        (void)Lib_DynArrayInit(&g_libWindowTopStack, 4, 5);
    }
    (void)Lib_DynArrayPush(&g_libWindowTopStack, &g_libWindowTop);

    g_libWindowList = 0;
    g_libWindowTop = 0;
    g_libDragWindow = 0;
    g_libResizeWindow = 0;
    g_libActiveWindow = 0;
    g_libPressedItemId = LIB_WINDOW_HIT_OUTSIDE;
    g_libPressedItem = 0;
    g_libWindowUnusedF4 = 0;
    g_libWindowUnusedAc = 0;
}
