#include "tc_rt.h"

/* Calls a guest function with r4 and r5 set (r6, r7 and the fr registers are left at zero). */
static void call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {{0, 0, 0, 0}, {0}};

    a.r[0] = r4;
    a.r[1] = r5;
    (void)tc_call(target, &a);
}

void fn_8c053f5c(s32 param_1)
{
    u32 r13;
    u32 r2;

    call_r4_r5(0x8c061498, 0x8c0fd58c, 0);

    /* Walk the linked list at global 0x8c0fc3d4 through the next pointer at +0x70. */
    r13 = rd32(0x8c0fc3d4);
    while (r13 != 0) {
        r2 = rd32(r13 + 0x30);
        if ((r2 & 0x80000000) != 0) {
            call_r4_r5(0x8c0635aa, r13, 0);
            call_r4_r5(0x8c061bc0, r13, 0);
            call_r4_r5(0x8c0635b8, r13 + 0x64, 0);
            call_r4_r5(0x8c061bbc, r13 + 0x58, r13 + 0x24);
        }
        r13 = rd32(r13 + 0x70);
    }

    call_r4_r5(0x8c063588, (u32)param_1 + 0x24, 0);
    call_r4_r5(0x8c061bb4, 0, 0);
    call_r4_r5(0x8c0636fa, 0, 0);
    call_r4_r5(0x8c0635b8, 0x8c0fc3d8, 0);
}
