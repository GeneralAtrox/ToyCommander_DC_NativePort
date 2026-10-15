#include "game.h"

/* Removes window from the g_libWindowList chain. Only the head case leaves g_libWindowTop alone. */
void Lib_WindowUnlink(LibWindow *window)
{
    LibWindow *prev;
    LibWindow *cur;

    if (g_libWindowList == 0) {
        return;
    }
    if (g_libWindowList == window) {
        g_libWindowList = window->next;
        return;
    }
    prev = g_libWindowList;
    cur = prev->next;
    while (cur != 0 && cur != window) {
        prev = cur;
        cur = cur->next;
    }
    if (cur != window) {
        return;
    }
    if (window->next == 0) {
        g_libWindowTop = prev;
    }
    prev->next = window->next;
    window->next = 0;
}
