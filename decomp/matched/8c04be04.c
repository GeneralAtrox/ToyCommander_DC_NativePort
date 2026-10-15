#include "tc_rt.h"

void fn_8c04be04(u32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;

    r10 = param_1;
    r11 = param_2;
    r12 = 128;
    r13 = 0x8c0da3b4u;

    do {
        /* bsr 0x8c04bcd0 with r4 = r13, r5 = r10, r6 = r11 */
        args.r[0] = r13;
        args.r[1] = r10;
        args.r[2] = r11;
        tc_call(0x8c04bcd0u, &args);

        r13 = r13 + 156u;

        /* bsr 0x8c04bcd0 with r4 = r13, r5 = r10, r6 = r11 */
        args.r[0] = r13;
        args.r[1] = r10;
        args.r[2] = r11;
        tc_call(0x8c04bcd0u, &args);

        r12 = r12 - 2u;
        r13 = r13 + 156u;
    } while ((s32)r12 > 0);

    /* jmp 0x8c04ab72: tail call, arguments as left by the last bsr */
    tc_call(0x8c04ab72u, &args);
}
