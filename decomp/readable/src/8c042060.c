#include "game.h"

/* Position callback for a projectile's sound: takes the projectile's position and velocity, and sets the gain to 0
 * while world sounds are muted, else 1. */
s32 Sound_PosProjectile(void *arg, Vec3 *pos, Vec3 *vel, f32 *pitch, s32 *positional, s32 want_pitch, f32 *gain)
{
    Projectile *projectile;

    (void)pitch;
    (void)positional;
    (void)want_pitch;

    if (g_worldSoundsMuted != 0) {
        *gain = 0.0f;
    } else {
        *gain = 1.0f;
    }

    projectile = (Projectile *)arg;
    *pos = projectile->xform.pos;
    *vel = projectile->dyn.velocity;
    return 1;
}
