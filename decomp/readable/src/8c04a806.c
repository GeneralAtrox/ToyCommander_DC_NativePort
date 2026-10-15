#include "game.h"

/* Plays two AICA channels together: each one is linked to the other, and both get the same one-shot flag. */
void SoundChan_StartPair(s32 chan_a, s32 chan_b, s32 oneshot)
{
    SoundChannel *a = &g_soundChannels[chan_a];
    SoundChannel *b = &g_soundChannels[chan_b];

    a->oneshot = (u8)oneshot;
    a->link = (u16)(SOUND_CHAN_LINKED | (u32)chan_b);
    a->play = 1;

    b->oneshot = (u8)oneshot;
    b->link = (u16)(SOUND_CHAN_LINKED | (u32)chan_a);
    b->play = 1;
}
