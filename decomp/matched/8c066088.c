#include "tc_rt.h"

void fn_8c066088(u32 param_1)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000;
    u32 i;

    /* mov r4,r5 */
    /* mov.l r4,@-r15: spill param_1 below the stack pointer */
    wr32(r15 - 4, param_1);
    /* _add #0x4,r15 (jmp delay slot): r15 back to its entry value */
    r15 = r15 - 4 + 4;

    /* jmp @r3 with r3 = 0x8c06ea36, r4 = 0x8c0a84bc, r5 = param_1 */
    args.r[0] = 0x8c0a84bc;
    args.r[1] = param_1;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(r15 + 4 * i);
    }
    (void)tc_call(0x8c06ea36, &args);
}
