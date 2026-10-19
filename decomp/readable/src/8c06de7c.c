#include "game.h"

enum { VIDEO_HANDLER_COUNT = 8 };

typedef LibVideo *(*VideoCreateFn)(void *data, s32 *enabled, s32 arg2, s32 arg3);

/* Tries each registered video handler in turn (while its enabled word is set) until one creates a stream
 * object for data; marks that object valid and returns it (NULL when none could). */
LibVideo *Lib_VideoCreate(void *data)
{
    /* Two tables follow g_movieAudioUsers: the create handlers, then their enabled words. */
    VideoCreateFn *handlers = (VideoCreateFn *)(void *)(&g_movieAudioUsers + 1);
    s32 *enabled = &g_movieAudioUsers + 1 + VIDEO_HANDLER_COUNT;
    LibVideo *video = NULL;
    int i;

    for (i = 0; i < VIDEO_HANDLER_COUNT; i++) {
        if (enabled[i] == 0) {
            break;
        }
        video = handlers[i](data, enabled, 0, 0);
        if (video != NULL) {
            break;
        }
    }

    if (video != NULL) {
        video->flags |= LIB_VIDEO_VALID;
    }
    return video;
}
