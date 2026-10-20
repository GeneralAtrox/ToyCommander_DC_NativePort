#include "game.h"

/* Puts a viewport's camera back to its defaults: the watch, lock and timers are cleared, the camera lag restarts
 * and the follow distance is set to VIEW_RESET_24C. */
void Viewport_ResetCamera(Viewport *vp)
{
    vp->value_08 = 0;
    vp->watched = NULL;
    vp->attacker = NULL;
    vp->lock = 0;
    vp->trigger_latch = 0;
    vp->halt_time = 0;
    vp->low_fuel_start = 0;
    vp->low_fuel_beeps = 0;
    vp->fire_start = 0;
    vp->last_shot = 0;
    vp->last_launch = 0;
    vp->cam_tilt = CAM_LAG_RESET;
    vp->cam_pitch_lag = 0;
    vp->cam_yaw_lag = 0;
    vp->mount_override = 0;
    vp->value_240 = -1;
    /* Two words of Viewport.unknown_244, not declared as fields. */
    *(u32 *)((u8 *)vp + 0x244) = 0;
    *(u32 *)((u8 *)vp + 0x248) = 0;
    vp->follow_dist = VIEW_RESET_24C;
    vp->bump_on = 0;
    vp->bump_dist = 0.0f;
}
