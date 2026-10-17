#include "tc_rt.h"

/* The original builds four 16-bit values from (r15 + const) differences. The r15 base
 * cancels out in every difference, so each value is a fixed constant:
 *   0x1010 - 0x254 = 0x0dbc   -> [0x8c09f320]
 *   0x100c - 0x254 = 0x0db8   -> [0x8c09f322]
 *   0x1008 - 0x254 = 0x0db4   -> [0x8c09f324]
 *   0x254  + 0x50  = 0x02a4   -> [0x8c09f326]
 * The stack frame is only used as an intermediate and is restored (r15 + 0x10c4) at exit. */
void fn_8c09ea20(void)
{
    wr16(0x8c09f320u, (u16)0x0dbcu);
    wr16(0x8c09f322u, (u16)0x0db8u);
    wr16(0x8c09f324u, (u16)0x0db4u);
    wr16(0x8c09f326u, (u16)0x02a4u);
}
