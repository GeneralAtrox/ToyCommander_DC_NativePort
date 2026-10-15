#include "game.h"

/* Adds a key handler to the window: its handler array grows by one entry and the old entries are copied over.
 * If the allocation fails the window keeps its old array (the key count is still incremented). */
void Lib_WindowAddKeyHandler(LibWindow *window, s32 key, LibWindowEventFn fn)
{
    s32 old_count = window->key_handler_count;
    LibWindowKeyHandler *old_handlers = window->key_handlers;
    u32 old_size;
    u32 new_size;
    LibWindowKeyHandler *handlers;

    window->key_handler_count = old_count + 1;
    old_size = (u32)old_count * (u32)sizeof(LibWindowKeyHandler);
    new_size = old_size + (u32)sizeof(LibWindowKeyHandler);

    handlers = (LibWindowKeyHandler *)Mem_AllocAligned(new_size);
    if (handlers == NULL) {
        return;
    }
    window->key_handlers = handlers;

    if (old_handlers != NULL) {
        memmove(handlers, old_handlers, old_size);
        Mem_FreeAligned(old_handlers);
    }

    handlers[old_count].key = key;
    handlers[old_count].fn = fn;
}
