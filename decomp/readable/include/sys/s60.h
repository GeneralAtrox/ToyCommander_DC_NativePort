/* S60: the demo-disc launcher state (the other Lib_Manifest* functions are SDK.json's).
 * Lib_ManifestGetState returns g_manifestState: 0 in the image; nonzero when the game was started by the
 * demo-disc launcher (Launcher_Init then reads the launcher's data, Lib_ManifestGetData). It sits in a data
 * block that starts with the magic 'GINS' at 0x8c0ad748 (bytes "SNIG"), which the launcher functions use. */
#ifndef S60_H
#define S60_H

#define LIB_MANIFEST_NONE 0u      /* g_manifestState: not started from the launcher */

#endif
