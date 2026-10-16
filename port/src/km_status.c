/* Toy Commander's platform layer: Kamui 2's status and timing calls, before there is a renderer (phase D), under
 * TC's registry names. Every render finishes at once, the texture queue is always idle, and the vertical blank is
 * the kit's (port_wait_vblank: the host clock at 60 Hz, the VGA mode, syCblCheck), which counts the blanks waited
 * for. kmRender waits for the next one, as the hardware flips at the vertical blank: without it the main loop ran
 * unthrottled (2 blanks in a 60 s run). */
#include "game.h"
#include "platform.h"

#define KM_OK 0

static s32 g_render_id;

u32 Km_GetFrameCounter(void) { return port_vblank_count(); }

s32 Km_GetQueueStatus(s32 id)
{
    (void)id;
    return PVR_QUEUE_IDLE;
}

s32 Km_GetTextureStatus(s32 id)
{
    (void)id;
    return PVR_RENDER_DONE_MAX;
}

s32 Km_WaitVSync(void)
{
    port_wait_vblank();
    return KM_OK;
}

/* Hands the scene to the (absent) renderer and waits for the vertical blank it flips at; returns its render id. */
s32 kmRender(u32 flip)
{
    (void)flip;
    (void)Km_WaitVSync();
    return ++g_render_id;
}
