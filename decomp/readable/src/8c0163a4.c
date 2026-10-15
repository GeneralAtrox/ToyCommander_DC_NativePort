#include "game.h"

/* Splits a time in milliseconds into minutes, seconds and hundredths of a second. */
void Time_SplitMs(u32 ms, u32 *out_min, u32 *out_sec, u32 *out_centis)
{
    u32 total_centis;
    u32 total_secs;
    u32 minutes;

    total_centis = Shc_DivU32(10, ms);
    total_secs = Shc_DivU32(100, total_centis);
    minutes = Shc_DivU32(60, total_secs);

    *out_min = minutes;
    *out_sec = total_secs - 60u * minutes;
    *out_centis = total_centis - 100u * total_secs;
}
