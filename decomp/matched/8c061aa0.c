#include "tc_rt.h"

void fn_8c061aa0(u32 param_1, u32 param_2)
{
    TcArgs a1 = {{0}, {0}, {0}, {0}};
    TcArgs a2 = {{0}, {0}, {0}, {0}};

    /* bsr 0x8c061abc, delay slot: mov r7,r4 */
    a1.r[0] = param_2;
    a1.r[2] = param_1;
    a1.r[3] = param_2;
    (void)tc_call(0x8c061abc, &a1);

    /* lds.l @r15+,PR: restores the caller's PR from the stack; no observable effect. */

    /* bra 0x8c061ad4, delay slot: mov r6,r4 (tail call) */
    a2.r[0] = param_1;
    a2.r[2] = param_1;
    a2.r[3] = param_2;
    (void)tc_call(0x8c061ad4, &a2);
    return;
}
