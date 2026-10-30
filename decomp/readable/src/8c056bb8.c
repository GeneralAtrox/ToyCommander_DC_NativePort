#include "game.h"

/* Sets up the display: frame buffer size, video cable and mode code from the display config and the
 * system settings, then the Kamui device, its line callback, the Kamui mode and the border colour. */
void Display_InitHardware(void)
{
    DisplayConfig *config;
    u32 flags;
    u32 sysFlags;
    u32 t;
    s32 bpp;
    u32 bppMode;

    config = g_displayConfig;
    if (config->width == 0) {
        config->width = DISPLAY_DEFAULT_WIDTH;
    }
    if (config->height == 0) {
        config->height = DISPLAY_DEFAULT_HEIGHT;
    }
    g_frameBufferHeight = (f32)config->height;
    g_frameBufferYScale = 1.0f;

    sysFlags = g_sysConfigFlags & 0x001f0000u;
    t = sysFlags == SYSCFG_VGA;
    if (t) {
        g_videoCable = 1;
        g_displayModeCode = 0x31u;
    } else {
        /* The cable depends on config bits 0x8000 and 0x10000 and on the broadcast bit 0x10000 of the system config. */
        flags = config->flags;
        if ((flags & 0x8000u) == 0) {
            if ((flags & 0x10000u) == 0) {
                t = sysFlags == 0x10000u;
                if (t) {
                    g_videoCable = 0;
                } else {
                    g_videoCable = VIDEO_CABLE_ALT;
                }
            } else {
                t = sysFlags == 0x10000u;
                if (!t) {
                    sh4_set_t(t);
                    App_Exit(0);
                    t = sh4_t();
                }
                g_videoCable = 0;
            }
        } else {
            t = sysFlags == 0x10000u;
            if (t) {
                sh4_set_t(t);
                App_Exit(0);
                t = sh4_t();
            }
            g_videoCable = VIDEO_CABLE_ALT;
        }

        sh4_set_t(t);
        g_displayModeCode = Display_FindModeCode(config->width, config->height, flags & DISPLAY_CFG_ALT_MODE);
        t = sh4_t();
    }

    sh4_set_t(t);
    Km_InitDevice(0u);
    Km_SetCallback11((KmCallbackFunc)Display_SelectLines);

    /* Kamui colour mode for the configured depth: 15, 24 and 32 bpp have one; others use 0. */
    bpp = config->bpp;
    if (bpp == 15) {
        bppMode = 1;
    } else if (bpp == 24) {
        bppMode = 4;
    } else if (bpp == 32) {
        bppMode = 5;
    } else {
        bppMode = 0;
    }
    t = bppMode != 0;

    sh4_set_t(t);
    kmSetDisplayMode(g_displayModeCode, bppMode, config->flags & DISPLAY_CFG_KM_ARG3,
                     config->flags & DISPLAY_CFG_KM_ARG4);
    Gfx_SetBorderColor(config->border_color);

    /* Two hardware registers at the end of the sequence are set to 12. */
    *(u32 *)(uintptr_t)0xff000038u = 12u;
    *(u32 *)(uintptr_t)0xff00003cu = 12u;
}
