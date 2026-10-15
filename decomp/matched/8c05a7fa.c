#include "tc_rt.h"

void fn_8c05a7fa(u32 param_1, u32 param_r4)
{
    /* The original also pushes r13 (at 0x8cffdffc) and PR (at 0x8cffdff8) before
       this store. Their values are not runtime state here, so those two slots are
       not written. */
    TcArgs args = {0};
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    TcArgs a4 = {0};
    u32 r13;
    u32 r1;

    /* mov.l r5,@r15 with r15 = 0x8cffdff4 */
    wr32(0x8cffdff4, param_1);

    /* jsr @r3 (0x8c077ab2): r4 = param_r4, r5 = 0x70000008 */
    args.r[0] = param_r4;
    args.r[1] = 0x70000008;
    r13 = tc_call(0x8c077ab2, &args);

    if (r13 != 0) {
        /* jsr 0x8c068370: r4 = r13, r5 = param_1 (reloaded from the stack), r6 = 255 */
        a1.r[0] = r13;
        a1.r[1] = rd32(0x8cffdff4);
        a1.r[2] = 0xff;
        tc_call(0x8c068370, &a1);

        /* jsr 0x8c04ca3c: r4 = r13 */
        a2.r[0] = r13;
        r1 = tc_call(0x8c04ca3c, &a2);

        /* jsr 0x8c067e88: r0 = r13 + 0x300 (delay slot add), r1 = result of 0x8c04ca3c */
        a3.r[0] = r13;
        a3.rlo[0] = r13 + 0x300;
        a3.rlo[1] = r1;
        tc_call(0x8c067e88, &a3);

        /* jmp 0x8c0593b2 (tail call): r4 = r13 */
        a4.r[0] = r13;
        tc_call(0x8c0593b2, &a4);
    }
}
