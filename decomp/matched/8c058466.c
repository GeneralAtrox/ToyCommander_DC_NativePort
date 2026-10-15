#include "tc_rt.h"

/* jsr to a no-argument callee. */
static void call_plain(u32 target)
{
    TcArgs args = {{0}, {0}, {0}};
    (void)tc_call(target, &args);
}

/* bsr to 0x8c058402. The original pushes r12 at sp-4 first, so that word is its stack argument s0. */
static void call_helper(u32 sp, u32 r4v, u32 r5v, u32 r6v, u32 r7v, u32 s0v)
{
    TcArgs args = {{r4v, r5v, r6v, r7v}, {0}, {s0v}};
    wr32(sp - 4, s0v);
    (void)tc_call(0x8c058402u, &args);
}

void fn_8c058466(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    /* Entry r15 is 0x8cffe000. The prologue pushes r13, r12, r11, r10 and PR (entry-4..entry-20)
     * and then reserves 0x18 bytes, so the frame base is entry-44. The entry values of r10..r13
     * and PR cannot be seen from C, so those five save slots are not written here. */
    u32 sp = 0x8cffe000u - 44u;
    s32 r10;
    s32 r11;
    s32 r12;
    s32 r13;
    f32 g;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;
    f32 b1;
    f32 b2;

    wr32(sp + 12, (u32)param_1);
    wr32(sp, (u32)param_2);
    wr32(sp + 8, (u32)param_3);
    wr32(sp + 4, (u32)param_4);

    r11 = param_2 >> 5;
    r10 = param_3 >> 5;
    r13 = param_1 >> 5;
    r12 = param_4 >> 5;

    if (rd32(0x8c0fce14u) != 0) {
        call_plain(0x8c07556cu);
        call_helper(sp, 0x83820040u, (u32)r13, (u32)r11, (u32)r10, (u32)r12);
    }
    if (rd32(0x8c0fce10u) != 0) {
        call_plain(0x8c07555cu);
        call_helper(sp, 0x81820040u, (u32)r13, (u32)r11, (u32)r10, (u32)r12);
    }
    if (rd32(0x8c0fce0cu) != 0) {
        call_plain(0x8c07554cu);
        call_helper(sp, 0xa4820000u, (u32)r13, (u32)r11, (u32)r10, (u32)r12);
    }
    if (rd32(0x8c0fce08u) != 0) {
        call_plain(0x8c07553cu);
        call_helper(sp, 0xa2820000u, (u32)r13, (u32)r11, (u32)r10, (u32)r12);
    }
    if (rd32(0x8c0fce04u) != 0) {
        call_plain(0x8c07552cu);
        call_helper(sp, 0xa0820000u, (u32)r13, (u32)r11, (u32)r10, (u32)r12);
    }

    g = rdf32(0x8c0fce1cu);

    t1 = sh4_ftrc((f32)(s32)rd32(sp) * g);
    b1 = (f32)t1;
    wrf32(sp + 0x10, b1);

    t2 = sh4_ftrc((f32)(s32)rd32(sp + 4) * g);
    b2 = (f32)t2;
    t3 = sh4_ftrc(b2);
    wrf32(sp + 0x14, b2);

    t4 = sh4_ftrc(b1);

    /* jmp to 0x8c06cb80 (tail call): the result is this void function's return. */
    {
        TcArgs args = {{rd32(sp + 12), (u32)t4, rd32(sp + 8), (u32)t3}, {0}, {0}};
        (void)tc_call(0x8c06cb80u, &args);
    }
}
