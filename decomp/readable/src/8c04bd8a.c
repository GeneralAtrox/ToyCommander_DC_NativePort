#include "game.h"

/* Per-frame sound update: loads the view transform, sets the listener velocity (zero when none is given, else
 * the velocity rotated into view space), updates every sound voice, then the sound channels. */
void Sound_Update(const Vec3 *listener_vel)
{
    s32 i;

    Xmtrx_LoadTransform(&g_viewTransform);
    if (listener_vel == 0) {
        g_listenerVel.x = 0.0f;
        g_listenerVel.y = 0.0f;
        g_listenerVel.z = 0.0f;
    } else {
        Xmtrx_TransformDir(&g_listenerVel, listener_vel);
    }
    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        SoundVoice_Update(&g_soundVoices[i]);
    }
    SoundChan_Update();
}
