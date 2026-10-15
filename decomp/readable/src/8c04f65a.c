#include "game.h"

/* Formats the RTC date into buf. The RTC is read again when the game clock has moved more than 1000 ticks
 * past the time of the last read. */
char *Clock_FormatDate(char *buf)
{
    u32 last_read;
    u32 now;
    u16 year;
    u32 year_offset;
    u32 month;
    u32 day;

    last_read = g_rtcReadMs;
    now = g_gameTime;
    if (now > last_read + 1000u) {
        g_rtcReadMs = now;
        Sy_RtcUpdate();
        syRtcGetDate(&g_rtcDate);
    }

    year = g_rtcDate.year;
    if (year >= 2000u) {
        year_offset = (u32)year - 2000u;
    } else {
        year_offset = (u32)year - 1900u;
    }

    month = (u32)g_rtcDate.month;
    day = (u32)g_rtcDate.day;
    sprintf(buf, g_strDateFormat, month, day, year_offset, (u32)(uintptr_t)buf);
    return buf;
}
