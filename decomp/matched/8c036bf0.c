#include "tc_rt.h"

static TcArgs args_r4(u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    return a;
}

static TcArgs args_r4_fr4(u32 r4, f32 fr4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.fr[0] = fr4;
    return a;
}

void fn_8c036bf0(s32 param_2, s32 param_3)
{
    u32 r13;
    u32 r12;
    u32 r11;
    TcArgs a;

    r13 = (u32)param_2;

    a = args_r4(r13);
    tc_call(0x8c01a4ce, &a);
    a = args_r4(r13);
    tc_call(0x8c0362c4, &a);

    if (param_3 == 0) {
        return;
    }

    r12 = rd32(r13 + 264);
    r11 = rd32(r13 + 268);

    a = args_r4(r13);
    tc_call(0x8c036670, &a);
    a = args_r4(r13);
    tc_call(0x8c03636a, &a);

    if (rd32(r11 + 324) == 0) {
        if ((rd32(r13 + 100) & 0x20000u) != 0) {
            a = args_r4(r13);
            if (tc_call(0x8c03b3fc, &a) == 0) {
                wr32(r13 + 100, rd32(r13 + 100) & 0xfffdffffu);
            }
        }
    }

    if ((rd32(r13 + 100) & 0x20000u) != 0) {
        wrf32(r11 + 352, 0.0f);
        a = args_r4_fr4(r12, rdf32(r11 + 348));
        (void)tc_callf(0x8c03c948, &a);
        a = args_r4(r12);
        (void)tc_call(0x8c03c854, &a);
    } else {
        a = args_r4_fr4(r12, rdf32(r11 + 348));
        (void)tc_callf(0x8c03c93c, &a);
        a = args_r4_fr4(r12, rdf32(r11 + 352));
        (void)tc_callf(0x8c03c954, &a);
        a = args_r4(r12);
        (void)tc_call(0x8c03d09e, &a);
    }

    a = args_r4(r13);
    tc_call(0x8c0364ae, &a);
    a = args_r4(r13);
    tc_call(0x8c03a63e, &a);

    a = args_r4(r13);
    (void)tc_call(0x8c036898, &a);
    return;
}
