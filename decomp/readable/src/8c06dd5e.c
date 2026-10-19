#include "game.h"

typedef s32 (*LibVideoStartHandler)(LibVideo *video);

/* Starts a valid video through its start handler (+0x4c); 0 when there is nothing to start. */
s32 Lib_VideoStart(LibVideo *video)
{
    LibVideoStartHandler start;

    if (video == NULL) {
        return 0;
    }
    if ((video->flags & LIB_VIDEO_VALID) == 0) {
        return 0;
    }
    start = *(LibVideoStartHandler *)((u8 *)video + 0x4c);
    if (start == NULL) {
        return 0;
    }
    return start(video);
}
