#include "game.h"

/* Position callback for locator sounds: has no position of its own, only sets the gain
 * to 0 while world sounds are muted and 1 otherwise. */
s32 Sound_PosLocator(void *arg, Vec3 *pos, Vec3 *vel, f32 *pitch, s32 *positional, s32 want_pitch, f32 *gain)
{
    (void)arg;
    (void)pos;
    (void)vel;
    (void)pitch;
    (void)positional;
    (void)want_pitch;
    if (g_worldSoundsMuted != 0) {
        *gain = 0.0f;
    } else {
        *gain = 1.0f;
    }
    return 1;
}
