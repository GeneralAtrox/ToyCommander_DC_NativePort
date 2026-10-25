#include "game.h"

void SoundPart_RandomizePitch(SoundPart *part)
{
    s32 n1;

    n1 = rand();
    part->pitch = sh4_fmac(3.051851e-05f, part->pitch_range * (f32)n1, part->pitch_min);
}
