#include "tc_rt.h"

void fn_8c056700(u32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};

    /* mov.l r4,@-r15: spill param_1 to the stack slot at 0x8cffe000-4 */
    wr32(0x8cffdffcu, param_1);

    /* mov.l 0x8c0a784c,r4 / mov r4,r5 (r5 = param_1) / jmp @r3 (0x8c06eb86), add #4,r15 */
    args.r[0] = 0x8c0a784cu;
    args.r[1] = param_1;
    (void)tc_call(0x8c06eb86u, &args);
    return;
}
