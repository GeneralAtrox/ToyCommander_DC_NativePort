#include "game.h"

/* Rebuilds the display device list with one Kamui device, named "Kamui V<library version>". */
s32 Lib_DisplayDriverEnum(void)
{
    KmVersionInfo info;
    LibDisplayDevice *dev;
    s32 count;

    g_displayDeviceCount = 0;
    if (Km_GetVersionInfo(&info) != 0) {
        return g_displayDeviceCount;
    }

    count = g_displayDeviceCount;
    dev = &g_displayDevices[count];
    sprintf(dev->name, g_strKamuiVersionFmt, info.size);
    Shc_StrCpyUnaligned(dev->description, dev->name, (u32)count);
    dev->type = LIB_DISPLAY_DEVICE_KAMUI;
    g_displayDeviceCount = count + 1;

    return g_displayDeviceCount;
}
