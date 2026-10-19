#include "game.h"

/* A movie stream: linked into its owner's stream list through next. */
typedef struct MovieStream {
    u32 unknown_00;
    u8 *owner;                  /* 0x04: list head at +0x5c, current stream at +0x60 */
    struct MovieStream *next;   /* 0x08 */
} MovieStream;

/* Unlinks a stream from its owner's list and releases it: back to the stream pool when there is one, else
 * to the heap. */
void Sdk_MovieStreamClose(void *stream)
{
    MovieStream *self = (MovieStream *)stream;
    MovieStream **list = (MovieStream **)(self->owner + 0x5c);
    /* the stream pool word that follows g_libGripIconPvr (word 1 non-zero while the pool is in use) */
    u32 *pool;

    if (*list == self) {
        *list = self->next;
    } else {
        MovieStream *node;

        for (node = *list; node != NULL; node = node->next) {
            if (node->next == self) {
                node->next = node->next->next;
            }
        }
    }
    *(u32 *)(self->owner + 0x60) = 0;   /* owner's current stream */

    pool = *(u32 **)(g_libGripIconPvr + 0x288);
    if (pool != NULL && pool[1] != 0) {
        fn_8c08ed9a((u32)(uintptr_t)self, 0, 0x18);
        self->unknown_00 = 0;
        return;
    }
    Mem_Free(self);
}
