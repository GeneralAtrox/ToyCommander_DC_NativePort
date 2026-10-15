#include "tc_rt.h"

/* Argument block for a call: r4..r7 = a0..a3, s[] = the words at sp (the caller's @(0..28,r15)). */
static void fill_args(TcArgs *a, u32 sp, u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 i;

    a->r[0] = a0;
    a->r[1] = a1;
    a->r[2] = a2;
    a->r[3] = a3;
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        a->rlo[i] = 0;
    }
}

/* jsr 0x8c067e88: its compared inputs are r0 and r1. */
static void call_067e88(u32 sp, u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;

    fill_args(&a, sp, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    (void)tc_call(0x8c067e88u, &a);
}

/* jsr 0x8c068320: its compared input is r4. Returns r0. */
static u32 call_068320(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;

    fill_args(&a, sp, r4, r5, r6, r7);
    return tc_call(0x8c068320u, &a);
}

/* jsr 0x8c0682e4: its compared inputs are r4 and r5. */
static void call_0682e4(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;

    fill_args(&a, sp, r4, r5, r6, r7);
    (void)tc_call(0x8c0682e4u, &a);
}

void fn_8c04ce18(u32 param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_s0)
{
    u32 sp;
    u32 r4;
    u32 r5;
    u32 r7;
    u32 r11;
    u32 r13;
    u32 c;
    u32 l;

    /* r15 after the prologue: 0x8cffe000 - 4 * 4 (saved r13, r12, r11, PR) - 0x100 (local buffer). */
    sp = 0x8cffe000u - 0x110u;
    r4 = 0;
    r5 = param_2;
    r7 = (u32)param_4;
    r11 = param_s0;
    r13 = sp;

    if (param_1 == 0) {
        return;
    }
    wr8(sp, 0);
    if (param_2 != 0 && rd8(param_2) != 0) {
        call_067e88(sp, r13, param_2, r4, r5, param_3, r7);
        while (rd8(r13) != 0) {
            r13++;
        }
        if (r13 != param_1 && rd8(r13 - 1) != ':') {
            wr8(r13, (u8)':');
            r13++;
        }
    }
    if (param_3 != 0 && rd8(param_3) != 0) {
        call_067e88(sp, r13, param_3, r4, r5, param_3, r7);
        while (rd8(r13 + 1) != 0) {
            r13++;
        }
        c = rd8(r13);
        r5 = (u32)(s32)(s8)c;
        if (c != '/' && c != '\\') {
            wr8(r13 + 1, (u8)'\\');
            wr8(r13 + 2, (u8)r4);
            r13++;
        }
        r13++;
    }
    if (param_4 != 0) {
        call_067e88(sp, r13, r7, r4, r5, param_3, r7);
        if (r11 != 0) {
            if (rd8(r11) != '.') {
                r4 = r13;
                l = call_068320(sp, r4, r5, param_3, r7);
                if (rd8(l + r13 - 1) != '.') {
                    r4 = r13;
                    r5 = 0x8c0a0220u;
                    call_0682e4(sp, r4, r5, param_3, r7);
                }
            }
            r4 = r13;
            r5 = r11;
            call_0682e4(sp, r4, r5, param_3, r7);
        }
    }
    call_067e88(sp, param_1, sp, r4, r5, param_3, r7);
}
