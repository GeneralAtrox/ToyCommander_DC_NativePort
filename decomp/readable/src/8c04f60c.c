#include "game.h"

/* Writes the RTC time as hh:mm:ss into buf, re-reading the RTC when the game clock has
   moved more than 1000 ticks past the last read. Returns buf. */
char *Clock_FormatTime(char *buf)
{
    SYS_RTC_DATE *date = &g_rtcDate;

    if (g_gameTime > g_rtcReadMs + 1000) {
        g_rtcReadMs = g_gameTime;
        Sy_RtcUpdate();
        syRtcGetDate(date);
    }
    ((s32 (*)(char *, ...))sprintf)(buf, g_strTimeFormat, date->hour, date->minute, date->second);
    return buf;
}
