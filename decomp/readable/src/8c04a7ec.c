#include "game.h"

/* Sets up a sound channel for playback: records whether it is one-shot and marks it to play. */
void SoundChan_Start(s32 chan, u32 unused_r5, s32 oneshot)
{
    SoundChannel *ch = &g_soundChannels[chan];

    (void)unused_r5;
    ch->oneshot = (u8)oneshot;
    ch->play = 1;
}
