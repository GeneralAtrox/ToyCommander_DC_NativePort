#include "game.h"

/* Updates a playing voice: its position callback places it, a placed voice gets its distance to the listener,
 * then its channels are updated with the gain the callback left. */
void SoundVoice_Update(SoundVoice *v)
{
    SoundPosFn pos_fn;
    f32 gain;
    s32 audible;

    gain = 1.0f;
    if (SoundVoice_Poll(v) == 0) {
        return;
    }

    pos_fn = v->pos_fn;
    if (pos_fn != NULL) {
        audible = pos_fn(v->cb_arg, &v->pos, SOUND_VOICE_VEL(v), &v->intensity, (s32 *)&v->has_pos,
                         (s32)v->busy, &gain);
        Xmtrx_LoadTransform(&g_viewTransform);
        if (audible == 0) {
            SoundVoice_Stop(v);
            return;
        }
    }

    if (v->has_pos != 0) {
        Xmtrx_TransformDir(SOUND_VOICE_VEL(v), SOUND_VOICE_VEL(v));
        VecAcc_Load(&v->pos);
        VecAcc_TransformPoint();
        VecAcc_Store(&v->view_pos[0]);
        v->dist[0] = VecAcc_Length();
    }

    SoundVoice_UpdateChannels(v, gain);
}
