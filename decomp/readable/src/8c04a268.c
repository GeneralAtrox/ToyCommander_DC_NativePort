#include "game.h"

/* A byte count in the units the AICA counts: halved for 16-bit samples, doubled for formats 2 and 3. */
static u32 sync_offset_for_format(u32 bytes, s32 format)
{
    if (format == 0) {
        return (u32)((s32)bytes >> 1);
    }
    if (format == 2 || format == 3) {
        return bytes << 1;
    }
    return bytes;
}

/* The sample rate of a pitch: base_rate * 2^(pitch / 12), wrapped into the driver's signed range. */
static u32 sync_rate_for_pitch(const SoundChannel *want)
{
    /* 0x3daaaaaa is the original's 1/12 constant (not the nearest float to 1/12), so its bits are kept. */
    u32 stepBits = 0x3daaaaaau;
    f32 rate;

    rate = (f32)(s32)want->base_rate * powf(2.0f, want->pitch * *(f32 *)&stepBits);
    if (!(2147483648.0f > rate)) {
        rate = rate - 4294967296.0f;
    }
    return (u32)sh4_ftrc(rate);
}

/* The port was playing something else: stop it and close it, and free the channel if it has no data.
 * Returns 0 when a driver call fails. */
static s32 sync_release(u32 port, const SoundChannel *want, SoundChannel *have)
{
    if (have->play != 0) {
        if (acDigiStop(port) == 0) {
            return 0;
        }
        have->play = 0;
    }
    if (have->open != 0) {
        if (acDigiClose(port) == 0) {
            return 0;
        }
        Mem_Zero(have, 0x24);
        if (want->data == NULL) {
            g_soundChanBusy[port] = 0;
        }
    }
    return 1;
}

/* Opens the port on the wanted sample. Returns 0 when the driver call fails. */
static s32 sync_open(u32 port, const SoundChannel *want, SoundChannel *have)
{
    u32 size = want->size;

    if (want->format >= 2 && have->oneshot != 0) {
        size -= 3;
    }
    if (acDigiOpen(port, (u32)(uintptr_t)want->data, size, (u32)want->format, want->rate) == 0) {
        return 0;
    }
    have->open = 1;
    have->serial = want->serial;
    have->data = want->data;
    have->size = want->size;
    have->format = want->format;
    have->base_rate = want->base_rate;
    have->rate = want->rate;
    have->volume = -1;  /* not known to the port: volume and pan are sent again */
    have->pan = -1;
    return 1;
}

/* Starts playing the wanted sample on the port. Returns 0 when the driver call fails. */
static s32 sync_play(u32 port, const SoundChannel *want, SoundChannel *have)
{
    u32 startOffset = sync_offset_for_format(have->size, have->format);
    s16 loopFlag = 0;

    if (want->oneshot == 0) {
        startOffset = 0;
    } else if (want->format >= 2) {
        startOffset -= 2;
        loopFlag = 4;
    }
    if (acDigiPlayWithParameters(port, (u32)(s32)want->volume, (u32)(s32)want->pan, 0, 0, 0, 0, 0,
                                 loopFlag, startOffset) == 0) {
        return 0;
    }
    have->oneshot = want->oneshot;
    have->volume = want->volume;
    have->pan = want->pan;
    have->play = 1;
    return 1;
}

/* Returns 0 when the driver call fails. */
static s32 sync_oneshot(u32 port, const SoundChannel *want, SoundChannel *have)
{
    u32 offset;

    if (want->oneshot != have->oneshot) {
        if (want->oneshot != 0) {
            offset = sync_offset_for_format(have->size, have->format) - 2;
            if (acDigiRequestEvent(port, offset) == 0) {
                return 0;
            }
        }
        have->oneshot = want->oneshot;
    }
    return 1;
}

/* Returns 0 when the driver call fails. */
static s32 sync_volume(u32 port, const SoundChannel *want, SoundChannel *have)
{
    if (want->volume == have->volume) {
        return 1;
    }
    if (acDigiSetVolume(port, (u32)(s32)want->volume) == 0) {
        return 0;
    }
    have->volume = want->volume;
    return 1;
}

/* Returns 0 when the driver call fails. */
static s32 sync_pan(u32 port, const SoundChannel *want, SoundChannel *have)
{
    if (want->pan == have->pan) {
        return 1;
    }
    if (acDigiSetPan(port, (u32)(s32)want->pan) == 0) {
        return 0;
    }
    have->pan = want->pan;
    return 1;
}

/* A linked channel plays together with its partner. Nothing is done when the partner is linked too.
 * Returns 0 when a driver call fails. */
static s32 sync_multi(u32 port, const SoundChannel *want)
{
    s32 partner = (s32)(s8)(u8)want->link;
    u32 upperMask = 0;
    u32 lowerMask = 0;

    if (g_soundChannels[partner].link != 0) {
        return 1;
    }
    acSetMultiPlayMask(port, &upperMask, &lowerMask);
    acSetMultiPlayMask((u32)partner, &upperMask, &lowerMask);
    if (acDigiMultiStop(upperMask, lowerMask) == 0) {
        return 0;
    }
    return acDigiMultiPlay(want->oneshot == 0 ? 0xff : 0, upperMask, lowerMask) != 0;
}

/* Brings one port to its wanted state. Returns 0 when a driver call fails, which stops the pass. */
static s32 sync_channel(u32 port, SoundChannel *want, SoundChannel *have)
{
    if (have->serial != want->serial) {
        if (sync_release(port, want, have) == 0) {
            return 0;
        }
    }
    if (want->play == 0) {
        return 1;
    }
    /* Compared as bits, as the original does (NaN and -0 differ from the float compare). */
    if (*(const u32 *)&have->pitch != *(const u32 *)&want->pitch) {
        want->rate = sync_rate_for_pitch(want);
        have->pitch = want->pitch;
    }
    if (want->open != have->open) {
        if (sync_open(port, want, have) == 0) {
            return 0;
        }
    }
    if (have->rate != want->rate) {
        if (acDigiSetSampleRate(port, want->rate) == 0) {
            return 0;
        }
        have->rate = want->rate;
    }
    if (want->link == 0 && have->play != want->play) {
        return sync_play(port, want, have);
    }
    if (sync_oneshot(port, want, have) == 0) {
        return 0;
    }
    if (sync_volume(port, want, have) == 0) {
        return 0;
    }
    if (sync_pan(port, want, have) == 0) {
        return 0;
    }
    if (want->link != 0) {
        if (sync_multi(port, want) == 0) {
            return 0;
        }
        have->play = 1;
        want->link = 0;
    }
    return 1;
}

/* Sends every AICA channel whose wanted state differs from the applied one, starting at the sync cursor and
 * moving the cursor on one channel per step over all 64 channels. Then the CD volume is sent if it changed.
 * A failed driver call ends the pass at once. */
void SoundChan_SyncPorts(void)
{
    s32 remaining;
    s32 chan;
    s32 cdVolume;

    for (remaining = SOUND_CHANNEL_COUNT; remaining > 0; remaining--) {
        chan = g_soundSyncChan;
        if (sync_channel((u32)chan, &g_soundChannels[chan], &g_soundChansApplied[chan]) == 0) {
            return;
        }
        if (g_soundSyncChan == SOUND_CHANNEL_COUNT - 1) {
            g_soundSyncChan = 0;
        } else {
            g_soundSyncChan = g_soundSyncChan + 1;
        }
    }

    cdVolume = g_cdVolume;
    if (g_cdVolumeApplied == cdVolume) {
        return;
    }
    if (acCdSetVolume((u32)cdVolume, (u32)cdVolume) == 0) {
        return;
    }
    g_cdVolumeApplied = g_cdVolume;
}
