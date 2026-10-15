#include "tc_rt.h"

/* Calls the original 3-argument function at target with r4, r5, r6 set. */
static void call_3(u32 target, u32 p4, u32 p5, u32 p6)
{
    TcArgs args = { { p4, p5, p6, 0 }, { 0 } };
    tc_call(target, &args);
}

void fn_8c05baac(s32 param_1, u32 param_2)
{
    u32 a = (u32)param_1;
    u32 b = param_2;
    TcArgs args = { { 0x8c0fc4dc, b, 0, 0 }, { 0 } };

    /* 8c0553fc(global 8c0fc4dc, b) */
    tc_call(0x8c0553fc, &args);

    /* 8c054958(a, a+0xc, b) ... same order as asm.txt 8c05bad0..8c05bb40 */
    call_3(0x8c054958, a, a + 0xc, b);
    call_3(0x8c054958, a + 0xc, a + 0x18, b);
    call_3(0x8c054958, a + 0x18, a + 0x24, b);
    call_3(0x8c054958, a + 0x24, a, b);
    call_3(0x8c054958, a + 0x30, a + 0x3c, b);
    call_3(0x8c054958, a + 0x3c, a + 0x48, b);
    call_3(0x8c054958, a + 0x48, a + 0x54, b);
    call_3(0x8c054958, a + 0x54, a + 0x30, b);
    call_3(0x8c054958, a, a + 0x30, b);
    call_3(0x8c054958, a + 0xc, a + 0x3c, b);
    call_3(0x8c054958, a + 0x18, a + 0x48, b);
    call_3(0x8c054958, a + 0x24, a + 0x54, b);
}
