#include "tc_rt.h"

void fn_8c0749aa(u32 param_1, u32 param_2)
{
    u32 r12 = param_1;
    u32 r13 = param_2;
    u32 r11 = 0x20;
    u32 local = 0x8cffdfecu; /* r15 after the pushes and the add #-4 (frame local) */
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r2;
    u8 b;

    b = rd8(r13);
    if (b == 0) {
        return;
    }
    do {
        a.r[0] = r12;
        a.r[1] = r13;
        a.r[2] = local;
        a.r[3] = 0;
        r13 = tc_call(0x8c0749e8u, &a);

        r2 = rd32(local);
        if ((s32)r2 > (s32)r11) {
            a.r[0] = r12;
            a.r[1] = rd32(local);
            a.r[2] = 0;
            a.r[3] = 0;
            (void)tc_call(0x8c0748f2u, &a);
        }
        b = rd8(r13);
    } while (b != 0);
}
