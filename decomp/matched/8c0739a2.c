#include "tc_rt.h"

static void clear_args(TcArgs *a)
{
    u32 k;
    for (k = 0u; k < 4u; k++) {
        a->r[k] = 0u;
        a->rlo[k] = 0u;
    }
    for (k = 0u; k < 8u; k++) {
        a->fr[k] = 0.0f;
        a->s[k] = 0u;
    }
}

/* Stack arguments of a callee: the words at @(0..28,r15) at the call. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 k;
    for (k = 0u; k < 8u; k++) {
        a->s[k] = rd32(sp + 4u * k);
    }
}

void fn_8c0739a2(void)
{
    TcArgs a;
    u32 sp = 0x8cffe000u - 28u;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 flag;
    u32 arg4;
    f32 fr3;

    clear_args(&a);
    a.r[0] = 0x10u;
    (void)tc_call(0x8c073908u, &a);

    r8 = 0x10u;
    r11 = 0x8c111268u;
    r13 = 0x8c111ee8u;
    r12 = 0x8c0a7880u;
    r9 = 0x8c0a7880u + 0x14u;

    while (r12 < r9) {
        if ((s32)rd32(r13) >= 50) {
            break;
        }

        r3 = rd32(r12 + 4u);
        r2 = rd32(r13);
        fr3 = (f32)(s32)r3;
        wrf32(r11 + (r2 << 6) + 0x34u, fr3);

        r2 = rd32(r12 + 8u);
        r3 = rd32(r13);
        fr3 = (f32)(s32)r2;
        wrf32(r11 + (r3 << 6) + 0x38u, fr3);

        r3 = rd32(r13);
        wr32(r11 + (r3 << 6) + 0x3cu, r8);

        r0 = rd32(r12 + 0x10u);
        if (r0 == 1u) {
            flag = 0x49u;
        } else {
            flag = 0x20u;
        }
        sp -= 4u;
        wr32(sp, flag);

        r1 = rd32(r12 + 8u);
        sp -= 4u;
        wr32(sp, r1);

        r3 = rd32(r12 + 4u);
        sp -= 4u;
        wr32(sp, r3);

        r2 = rd32(r12 + 0xcu) << 2;
        r3 = rd32(0x8c0a89dcu + r2);
        sp -= 4u;
        wr32(sp, r3);

        sp -= 4u;
        wr32(sp, 0x8c0a274cu);

        arg4 = r11 + (rd32(r13) << 6);
        clear_args(&a);
        a.r[0] = arg4;
        fill_stack_args(&a, sp);
        (void)tc_call(0x8c06829cu, &a);
        sp += 20u;

        r2 = rd32(r13);
        r12 += 0x14u;
        r2 += 1u;
        wr32(r13, r2);
    }
}
