#include "tc_rt.h"

f32 fn_8c0636c2(void)
{
    TcArgs args = {0};
    f32 fr0;

    /* sts.l PR,@-r15 is not reproduced: the runtime exposes no PR value, and lds.l @r15+,PR
       restores PR on exit, so the function's visible effects do not depend on it. */

    /* jsr @r3 (r3 = 0x8c061208): fr12..fr15 stay as runtime state, the callee reads them as they are. */
    fr0 = tc_callf(0x8c061208u, &args);

    /* _nop in the delay slot: nothing to do. */

    /* rts with _fsqrt fr0 in its delay slot: the square root runs before the return. */
    return sh4_fsqrt_rm(fr0);
}
