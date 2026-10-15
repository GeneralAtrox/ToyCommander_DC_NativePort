#include "tc_rt.h"

void fn_8c063368(s32 param_1, u32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r13 = (u32)param_1;

    /* mov.l r5,@r15 with r15 = 0x8cffdff4 after the two pushes and add #-4 */
    wr32(0x8cffdff4u, param_2);

    /* jsr 0x8c0613cc, delay slot mov r5,r4 */
    a.r[0] = param_2;
    a.r[1] = param_2;
    (void)tc_callf(0x8c0613cc, &a);

    /* jsr 0x8c061eac, delay slot mov r13,r4 */
    a.r[0] = r13;
    (void)tc_call(0x8c061eac, &a);

    /* jsr 0x8c06141c, delay slot add #0x24,r4 */
    a.r[0] = r13 + 0x24u;
    (void)tc_call(0x8c06141c, &a);

    /* jsr 0x8c062d5a, delay slot add #0x78,r4 */
    a.r[0] = r13 + 0x78u;
    a.r[1] = r13 + 0x24u;
    a.r[2] = r13 + 0x6cu;
    (void)tc_call(0x8c062d5a, &a);
}
