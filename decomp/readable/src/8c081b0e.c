#include "game.h"

/* Returns the demo-disc launcher state: LIB_MANIFEST_NONE unless the game was started by the launcher. */
u32 Lib_ManifestGetState(void)
{
    return g_manifestState;
}
