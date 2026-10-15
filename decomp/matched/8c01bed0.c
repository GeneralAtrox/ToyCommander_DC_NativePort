#include "tc_rt.h"

f32 fn_8c01bed0(void)
{
    f32 fr0;

    fr0 = 1.0f;     /* fldi1 fr0 */
    fr0 = -fr0;     /* _fneg fr0, delay slot of rts */
    return fr0;     /* rts */
}
