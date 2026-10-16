#include "game.h"

/* Adds one "Kamui V<version>" display device to g_displayDevices and returns the device count. */
s32 Lib_DisplayDriverEnum(void)
{
    LibDisplayDevice *device;
    u32 version;
    s32 index;

    version = 0u;
    g_displayDeviceCount = 0;
    if (Km_GetVersionInfo(&version) != 0u) {
        return g_displayDeviceCount;
    }

    index = g_displayDeviceCount;
    device = &g_displayDevices[index];
    sprintf(device->name, g_strKamuiVersionFmt, version);
    Shc_StrCpyUnaligned(device->description, device->name, 0u);
    device->type = LIB_DISPLAY_DEVICE_KAMUI;
    g_displayDeviceCount = index + 1;

    return g_displayDeviceCount;
}
