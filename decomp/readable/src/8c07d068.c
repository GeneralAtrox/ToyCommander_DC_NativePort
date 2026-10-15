#include "game.h"

void Lib_WindowStackPop(void)
{
    (void)Lib_DynArrayPop(&g_libWindowListStack, &g_libWindowList);

    (void)Lib_DynArrayPop(&g_libWindowTopStack, &g_libWindowTop);
    return;
}
