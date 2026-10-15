#include "game.h"

/* Positions a voice relative to each listener (view-space position and distance), then updates its channels
 * with the gain the position callback chose. */
void SoundVoice_UpdateMulti(SoundVoice *v, Transform **listeners, s32 count)
{
    f32 gain = 1.0f;
    s32 i;

    if (SoundVoice_Poll(v) == 0) {
        return;
    }

    if (v->pos_fn != NULL) {
        if (v->pos_fn(v->cb_arg, &v->pos, SOUND_VOICE_VEL(v), &v->intensity,
                      (s32 *)&v->has_pos, (s32)v->busy, &gain) == 0) {
            SoundVoice_Stop(v);
            return;
        }
    }

    if (v->has_pos != 0u) {
        Vec3 *view_pos = SOUND_VOICE_VIEW_POS(v);
        f32 *dist = SOUND_VOICE_DIST(v);

        for (i = 0; i < count; i++) {
            Xmtrx_LoadInverseTransform(listeners[i]);
            VecAcc_Load(&v->pos);
            VecAcc_TransformPoint();
            VecAcc_Store(&view_pos[i]);
            dist[i] = VecAcc_Length();
        }
    }

    SoundVoice_UpdateChannelsMulti(v, count, gain);
}
