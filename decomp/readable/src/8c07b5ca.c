#include "game.h"

/* Calls every key handler of the window registered for this key, in table order. */
void Lib_WindowDispatchKey(LibWindow *window, s32 key)
{
    LibWindowKeyHandler *handlers = window->key_handlers;
    s32 count = window->key_handler_count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (handlers[i].key == key) {
            handlers[i].fn(window, key);
        }
    }
}
