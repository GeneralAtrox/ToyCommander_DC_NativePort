#include "game.h"

/* Frees the list's two owned blocks (if set), then the list header itself. */
void Lib_TokenListFree(LibTokenList *list)
{
    if (list == 0) {
        return;
    }

    if (list->unknown_00 != 0u) {
        Mem_FreeAligned((void *)(uintptr_t)list->unknown_00);
    }

    if (list->tokens != 0) {
        Mem_FreeAligned(list->tokens);
    }

    Mem_FreeAligned(list);
}
