/* Platform layer: Kamui's status and timing calls, before there is a renderer (phase D). Every render finishes at
 * once, the texture queue is always idle, and the vertical blank is the host clock at 60 Hz (the VGA mode,
 * syCblCheck). The frame counter counts vertical blanks waited for. kmRender waits for the next one, as the
 * hardware flips at the vertical blank: without it the main loop ran unthrottled (2 blanks in a 60 s run). */
#include "game.h"
#include "platform.h"

#define VSYNC_HZ 60u
#define KM_OK 0

static u32 g_frames;
static s32 g_render_id;

u32 Km_GetFrameCounter(void) { return g_frames; }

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

/* Waits for the next 1/60 s boundary of the host clock. */
s32 Km_WaitVSync(void)
{
    u64 next = host_ticks(VSYNC_HZ) + 1u;
    while (host_ticks(VSYNC_HZ) < next) host_sleep_ms(1);
    g_frames++;
    return KM_OK;
}

/* Hands the scene to the (absent) renderer and waits for the vertical blank it flips at; returns its render id. */
s32 kmRender(u32 flip)
{
    (void)flip;
    (void)Km_WaitVSync();
    return ++g_render_id;
}
