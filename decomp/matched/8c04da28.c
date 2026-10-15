#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

s32 fn_8c04da28(u32 param_1, u32 param_2, s32 param_3)
{
    /* r15 in the body: 0x8cffe000 less the 0x24 bytes of saved registers and frame */
    u32 sp = 0x8cffdfdc;
    TcArgs args = {0};
    u32 r9 = param_2;
    u32 r10 = param_1;
    s32 r13 = param_3;
    s32 c0;
    s32 c_old;
    s32 count;
    u32 r3;
    u32 ret;

    wr32(sp + 4, (u32)param_3);
    c0 = (s32)rd32(0x8c0a7594);

    if (c0 < 2048) {
        if (r13 <= 0) {
            goto END;
        }
        do {
            c_old = (s32)rd32(0x8c0a7594);
            r13 -= 1;
            wr32(0x8c0a7594, (u32)c_old + 1);
            wr8(r9, rd8(rd32(0x8c0df82c) + (u32)c_old));
            r9 += 1;
            if (r13 <= 0) {
                goto END;
            }
        } while ((s32)rd32(0x8c0a7594) < 2048);
    }

    if (r13 > 0) {
        if (r13 >= 2048) {
            args.r[0] = 2048;
            args.r[1] = (u32)c0;
            args.r[2] = (u32)param_3;
            args.rlo[0] = 2048;
            args.rlo[1] = (u32)r13;
            fill_stack_args(&args, sp);
            count = (s32)tc_call(0x8c067c64, &args);
            wr32(sp, (u32)count);

            args.r[0] = r10;
            args.r[1] = (u32)count;
            args.r[2] = r9;
            fill_stack_args(&args, sp);
            if (tc_call(0x8c0b2932, &args) != 0) {
                goto END;
            }
            do {
                args.r[0] = r10;
                fill_stack_args(&args, sp);
                ret = tc_call(0x8c0b2d0c, &args);
            } while (ret == 1);
            r3 = rd32(sp) << 11;
            r13 = (s32)((u32)r13 - r3);
            wr32(sp, r3);
            r9 += r3;
        }

        if (r13 > 0) {
            args.r[0] = r10;
            args.r[1] = 1;
            args.r[2] = rd32(0x8c0df82c);
            fill_stack_args(&args, sp);
            if (tc_call(0x8c0b2932, &args) != 0) {
                goto END;
            }
            do {
                args.r[0] = r10;
                fill_stack_args(&args, sp);
                ret = tc_call(0x8c0b2d0c, &args);
            } while (ret == 1);
            args.r[0] = r9;
            args.r[1] = rd32(0x8c0df82c);
            args.r[2] = (u32)r13;
            fill_stack_args(&args, sp);
            tc_call(0x8c04efa8, &args);
            wr32(0x8c0a7594, (u32)r13);
            r13 = 0;
        }
    }

END:
    return (s32)(rd32(sp + 4) - (u32)r13);
}
