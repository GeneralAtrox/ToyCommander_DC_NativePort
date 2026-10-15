#include "tc_rt.h"

void fn_8c0738ac(u32 param_1)
{
    TcArgs a;
    u32 i;

    /* mov.l r4,@-r15 : push param_1 at r15-4 (r15 = 0x8cffe000 at entry) */
    wr32(0x8cffdffcu, param_1);

    /* r5 = r4 (param_1), r4 = 0x8c0a89bc, r3 = 0x8c06eb6a; add #4,r15 in delay slot; jmp @r3 */
    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    a.r[0] = 0x8c0a89bcu;
    a.r[1] = param_1;

    tc_call(0x8c06eb6au, &a);
}
