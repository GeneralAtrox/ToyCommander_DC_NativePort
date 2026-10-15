#include "game.h"

// Sets whether the strip-head global params are blocked.
void StripHead_BlockGlobalParams(u32 blocked)
{
    g_mouseCursorHidden = blocked;
}
