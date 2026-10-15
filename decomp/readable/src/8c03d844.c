#include "game.h"

/* Sets bit 2 in the flag word at flags. */
void Flags_Set4(u32 *flags)
{
    *flags |= 0x4;
}
