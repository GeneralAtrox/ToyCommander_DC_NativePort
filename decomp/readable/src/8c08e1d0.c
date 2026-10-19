#include "game.h"

/* Sets up a movie sound ring: its left/right buffers, sample count, mode,
 * channel count and rate. Non-positive values keep the current setting. The
 * ring must already have a channel count. The right buffer is the left one
 * unless the ring is stereo. */
void Sdk_MovieSndRingSetup(void *ring, void *left, void *right, s32 samples, s32 mode, s32 channels, s32 rate)
{
    u32 *words = (u32 *)ring;

    if (ring == 0) {
        return;
    }
    if (words[6] == 0) {
        return;
    }
    if (channels <= 0) {
        channels = (s32)words[6];
    }
    if (left != 0) {
        words[0] = (u32)(uintptr_t)left;
    }
    if (right != 0 || (s32)words[6] != channels) {
        if (channels == 2) {
            words[1] = (u32)(uintptr_t)right;
        } else {
            words[1] = words[0];
        }
    }
    words[3] = 0;
    if (samples > 0) {
        words[2] = (u32)samples;
    }
    if (mode > 0) {
        words[4] = (u32)mode;
    }
    if (channels > 0) {
        words[6] = (u32)channels;
    }
    if (rate > 0) {
        words[7] = (u32)rate;
    }
}
