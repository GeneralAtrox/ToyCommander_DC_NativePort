#include "tc_rt.h"

void fn_8c04c080(void)
{
    /* mov.l 0x8c04c1e0,r2 (= 0x8c0df1c0); mov #0,r3; rts; mov.l r3,@r2 */
    wr32(0x8c0df1c0u, 0u);
}
