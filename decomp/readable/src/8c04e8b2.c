#include "game.h"

/* Stores the stereo flag in bit 0 of g_sysConfigFlags, then tells the
   sound config code the inverted mode. */
void Sound_SetStereo(s32 stereo)
{
    u32 flags;

    flags = g_sysConfigFlags;
    flags = (flags & ~1u) | (u32)stereo;
    g_sysConfigFlags = flags;

    Sy_CfgSetSoundMode(stereo ^ 1);
}
