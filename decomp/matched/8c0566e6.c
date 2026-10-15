#include "tc_rt.h"

void fn_8c0566e6(u32 param_1)
{
    TcArgs args = {{0x8c0a784cu, param_1}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* add #-0x4,r15 / mov.l r4,@r15 is a store to the stack slot at r15-4; the SP value is not
     * exposed by the runtime API, so that dead scratch store is not reproduced here. */

    /* mov r4,r5; mov.l ...,r3 (0x8c06ebc4); mov.l ...,r4 (0x8c0a784c); jmp @r3; add #4,r15 */
    (void)tc_call(0x8c06ebc4u, &args);
    return;
}
