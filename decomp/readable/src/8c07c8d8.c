#include "game.h"

/* Moves a window to the top of the window list and renumbers the depths of all windows, counting up from
 * g_libWindowDepthBase by g_libWindowDepthStep for each window. */
void Lib_WindowBringToFront(LibWindow *window)
{
    LibWindow *tail;
    LibWindow *node;
    f32 step;
    f32 depth;

    if (g_libWindowTop == window) {
        return;
    }

    g_libWindowsDirty = 1u;
    if (g_libWindowList == NULL) {
        g_libWindowList = window;
    } else {
        tail = g_libWindowList;
        if (tail->next != NULL) {
            Lib_WindowUnlink(window);
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = window;
            window->next = NULL;
        }
        g_libWindowTop = window;
    }

    step = g_libWindowDepthStep;
    depth = g_libWindowDepthBase;
    for (node = g_libWindowList; node != NULL; node = node->next) {
        node->depth[0] = depth;
        depth = depth + step;
        node->depth[1] = depth;
        depth = depth + step;
    }
}
