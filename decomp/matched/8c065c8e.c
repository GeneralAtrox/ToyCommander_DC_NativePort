#include "tc_rt.h"

static void call_8c0566da(u32 arg)
{
    TcArgs args = { 0 };
    args.r[0] = arg;
    (void)tc_call(0x8c0566da, &args);
}

static void call_8c05cc08(u32 arg)
{
    TcArgs args = { 0 };
    args.r[0] = arg;
    (void)tc_call(0x8c05cc08, &args);
}

/* LAB_8c065ce4: if the word at base+0x70 is non-zero, call 8c0566da with it. */
static void check_slot(u32 base)
{
    u32 v = rd32(base + 0x70u);
    if (v != 0u) {
        call_8c0566da(v);
    }
}

void fn_8c065c8e(s32 param_1, u32 param_2)
{
    s32 r11;
    u32 r13;
    u32 r4;
    u32 sel;

    r11 = param_1;
    r13 = param_2;
    r4 = rd32(r13);
    r13 += 4u;
    if (r11 > (s32)r4) {
        r11 = (s32)r4;
    }
    while (r11 > 0) {
        sel = rd32(r13);
        r13 += 4u;
        if (sel == 1u) {
            call_8c0566da(rd32(r13 + 0x70u));
            r13 += 140u;
        } else if (sel == 2u) {
            call_8c05cc08(r13 + 0x70u);
            r13 += 140u;
            r13 += 140u;
            check_slot(r13);
            r13 += 140u;
        } else if (sel == 4u) {
            r13 += 140u;
            check_slot(r13);
            r13 += 140u;
        } else if (sel == 5u) {
            check_slot(r13);
            r13 += 140u;
        }
        r11 -= 1;
    }
}
