#include "game.h"

void Random_SeedFromRtc(void)
{
    SYS_RTC_DATE sYS_RTC_DATE;

    Sy_RtcUpdate();
    syRtcGetDate(&sYS_RTC_DATE);
    srand((u32)sh4_ftrc(sh4_fmac(3600.0f, (f32)(s32)(u32)(u8)(u32)(s32)(s8)sYS_RTC_DATE.hour, (f32)(s32)(u32)(u8)(u32)(s32)(s8)sYS_RTC_DATE.minute * 60.0f)) + (u32)(u8)(u32)(s32)(s8)sYS_RTC_DATE.second);
}
