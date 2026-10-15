#include "game.h"

/* Seeds the C random generator from the current RTC time:
 * seed = hour * 3600 + minute * 60 + second. */
void Random_SeedFromRtc(void)
{
    SYS_RTC_DATE date = { 0 };
    f32 secondsOfHour;
    s32 seed;

    Sy_RtcUpdate();
    syRtcGetDate(&date);

    secondsOfHour = (f32)date.minute * 60.0f;
    secondsOfHour = ((f32)date.hour * 3600.0f) + secondsOfHour;
    seed = sh4_ftrc(secondsOfHour);

    srand((u32)seed + date.second);
}
