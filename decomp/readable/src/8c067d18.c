#include "game.h"

/* Unsigned divide of a time value by a divisor; a zero divisor sets errno to DIV0 and returns 0. */
u32 Shc_DivU32(u32 divisor, u32 dividend)
{
    if (divisor == 0) {
        g_errno = SHC_ERRNO_DIV0;
        return 0;
    }
    return dividend / divisor;
}
