#include "tc_rt.h"

void fn_8c06dd40(s32 param_1)
{
    TcArgs args = {0};
    u32 r14;
    u32 target;

    /* mov.l r14,@-r15 : push the entry r14 */
    wr32(0x8cffdffcu, sh4_r(14));

    /* mov r4,r14 */
    r14 = (u32)param_1;

    /* tst r14,r14 ; bt epilogue */
    if (r14 == 0u) {
        return;
    }

    /* mov r14,r0 ; mov.b @(7,r0),r0 ; tst #0x80,r0 ; bt epilogue */
    if ((rd8(r14 + 7u) & 0x80u) == 0u) {
        return;
    }

    /* mov.l @(0x2c,r14),r1 ; mov r14,r4 ; jmp @r1 (tail call) */
    target = rd32(r14 + 0x2cu);
    args.r[0] = r14;
    (void)tc_call(target, &args);
    return;
}
