#include "tc_rt.h"

s32 fn_8c05c79a(u32 param_1, u32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r13..r8 and PR (0x1c bytes), then
     * add #-0x28 reserves the locals, so the frame base in the body is 0x8cffe000 - 0x44. */
    u32 fp = 0x8cffdfbcu;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13;
    u32 end;
    u32 tag;
    u32 str;
    u32 r0v;
    TcArgs a = {{0}, {0}, {0}, {0}};

    wr32(fp + 0x00, param_1);
    wr32(fp + 0x04, param_2);
    wr32(fp + 0x0c, (u32)param_3);

    a.r[0] = param_1;
    r13 = tc_call(0x8c04ead0u, &a);
    if (r13 == 0) {
        return 0;
    }

    wr32(fp + 0x14, r12);
    end = r13 + rd32(0x8c0fc0bcu);
    wr32(fp + 0x08, end);
    wr32(fp + 0x10, r13);
    wr32(fp + 0x24, r12);
    wr32(fp + 0x1c, r12);
    if (r13 >= end) {
        goto after_loop;
    }

loop:
    tag = rd32(r13);
    r13 += 4;
    r12 = rd32(r13);
    r13 += 4;
    if (tag == 0x59444f42u) {
        if (rd16(r13) == 5) {
            a.r[0] = r12;
            r11 = tc_call(0x8c04f0ccu, &a);
            if (r11 == 0) {
                goto alloc_fail;
            }
            a.r[0] = r11;
            a.r[1] = r13;
            a.r[2] = r12;
            (void)tc_call(0x8c04efa8u, &a);
            wr32(fp + 0x14, r12);
            if (rd32(fp + 0x04) != 0) {
                wr32(rd32(fp + 0x04), r12);
            }
            goto loop_tail;
        }
        wr32(0x8c0dfb50u, 4);
        wr32(fp - 4, rd32(fp));
        str = 0x8c0a09e0u;
        goto error_call;
    }
    if (tag == 0x5354414du) {
        wr32(fp + 0x18, r13);
        a.rlo[0] = 0x34u;
        a.rlo[1] = r12;
        r0v = tc_call(0x8c067d18u, &a);
        wr32(fp + 0x1c, r0v);
    } else if (tag == 0x53584554u) {
        wr32(fp + 0x20, r13);
        a.r[0] = r13;
        a.r[1] = r12;
        r0v = tc_call(0x8c04f748u, &a);
        wr32(fp + 0x24, r0v);
    }

loop_tail:
    r13 += r12;
    if (r13 < rd32(fp + 0x08)) {
        goto loop;
    }

after_loop:
    if (r11 != 0 && rd32(fp + 0x0c) != 0) {
        wr32(fp - 4, 0x8c05c62au);
        wr32(fp - 8, fp + 0x18);
        a.r[0] = r11;
        a.r[1] = 0x8c0562c0u;
        a.r[2] = fp + 0x20;
        a.r[3] = 0x8c073766u;
        a.s[0] = fp + 0x18;
        a.s[1] = 0x8c05c62au;
        (void)tc_call(0x8c05c710u, &a);
    }
    wr32(0x8c0fc0bcu, rd32(fp + 0x14));
    goto free_base;

alloc_fail:
    wr32(0x8c0dfb50u, 1);
    wr32(fp - 4, rd32(fp));
    str = 0x8c0a0a00u;

error_call:
    wr32(fp - 8, str);
    a.r[0] = 0x8c0dfb54u;
    a.s[0] = str;
    a.s[1] = rd32(fp - 4);
    (void)tc_call(0x8c06829cu, &a);

free_base:
    a.r[0] = rd32(fp + 0x10);
    (void)tc_call(0x8c04f102u, &a);
    return (s32)r11;
}
