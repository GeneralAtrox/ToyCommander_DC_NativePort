#include "game.h"

/* Returns PVR_BUSY while Kamui still has a texture queued, 0 once its queue is idle. */
u32 Pvr_TextureQueueBusy(void)
{
    u32 frame;
    s32 status;

    frame = Km_GetFrameCounter();
    status = Km_GetQueueStatus((s32)frame);
    if (status == PVR_QUEUE_IDLE) {
        return 0;
    }
    return PVR_BUSY;
}
