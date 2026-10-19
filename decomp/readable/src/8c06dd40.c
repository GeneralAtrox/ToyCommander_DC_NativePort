#include "game.h"

typedef void (*LibVideoHandler)(LibVideo *video);

/* Destroys a valid video object by calling its destroy handler (+0x2c). */
void Lib_VideoDestroy(LibVideo *video)
{
    LibVideoHandler destroy;

    if (video == NULL) {
        return;
    }
    if ((video->flags & LIB_VIDEO_VALID) == 0) {
        return;
    }
    destroy = *(LibVideoHandler *)((u8 *)video + 0x2c);
    destroy(video);
}
