#include "game.h"

/* Resets the screen margin tables to defaults. The values depend on the
   result of the syCblCheck() test. */
void ScreenMargins_SetDefaults(void)
{
    s32 i;

    if (syCblCheck() == 0) {
        for (i = 0; i < 4; i++) {
            g_screenMargins[i] = 4;
            g_screenMarginsEdit[i] = 4;
        }
        return;
    }

    g_screenMargins[0] = 0x12;
    g_screenMarginsEdit[0] = 0x12;
    g_screenMargins[1] = 0x22;
    g_screenMarginsEdit[1] = 0x22;
    g_screenMargins[2] = 0x12;
    g_screenMarginsEdit[2] = 0x12;
    g_screenMargins[3] = 0x22;
    g_screenMarginsEdit[3] = 0x22;
}
