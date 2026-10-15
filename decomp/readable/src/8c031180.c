#include "game.h"

/* Plays a sound at no fixed position; the position callback, if any, is asked for it on each update. */
void Menu_PlaySound(const SoundDef *def, f32 intensity, SoundPosFn pos_fn, void *cb_arg)
{
    (void)Sound_Play(def, 0, pos_fn, cb_arg, intensity, 1);
}
