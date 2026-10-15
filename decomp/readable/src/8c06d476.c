#include "game.h"

/* Queues `samples` 16-bit samples of left and right audio for the two AICA rings. The ring position is the
 * low 16 bits of the running sample count; a block that crosses the end of the ring is split in two. */
void Lib_MovieAudioWrite(LibMoviePlayer *player, const u8 *left, const u8 *right, s32 samples)
{
    u32 ring_pos;
    u32 head_samples;
    u32 tail_samples;

    ring_pos = player->samples_written & 0xffffu;
    player->samples_written += (u32)samples;

    head_samples = (u32)samples;
    if (samples >= (s32)(0x10000u - ring_pos)) {
        head_samples = 0x10000u - ring_pos;
    }
    tail_samples = (u32)samples - head_samples;

    SoundRam_Write((void *)(uintptr_t)(player->sound_ram_left + ring_pos * 2u), left,
                   (s32)(head_samples * 2u));
    if (player->sound_ram_right != 0u) {
        SoundRam_Write((void *)(uintptr_t)(player->sound_ram_right + ring_pos * 2u), right,
                       (s32)(head_samples * 2u));
    }

    if (tail_samples != 0u) {
        SoundRam_Write((void *)(uintptr_t)player->sound_ram_left, left + head_samples * 2u,
                       (s32)(tail_samples * 2u));
        if (player->sound_ram_right != 0u) {
            SoundRam_Write((void *)(uintptr_t)player->sound_ram_right, right + head_samples * 2u,
                           (s32)(tail_samples * 2u));
        }
    }
}
