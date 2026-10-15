#include "tc_rt.h"

/* Callee stack arguments: the words at @(0,r15)..@(28,r15) at the call, with r15 = sp. */
static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

/* jsr with r4..r6 set (no callee here compares r7) and the stack words read from sp. */
static u32 call_regs(u32 target, u32 r4, u32 r5, u32 r6, u32 sp)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    load_stack_args(&args, sp);
    return tc_call(target, &args);
}

/* jsr 0x8c067e88: compares r0 and r1 (rlo), not only r4-r6. */
static void call_8c067e88(u32 r4, u32 r5, u32 r6, u32 r0, u32 r1, u32 sp)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.rlo[0] = r0;
    args.rlo[1] = r1;
    load_stack_args(&args, sp);
    tc_call(0x8c067e88, &args);
}

/* Stores the error code, pushes arg at sp-4 and msg at sp-8, then calls the error reporter. */
static void report_error(u32 sp, u32 code, u32 msg, u32 arg)
{
    wr32(0x8c0dfb50, code);
    wr32(sp - 4, arg);
    wr32(sp - 8, msg);
    call_regs(0x8c06829c, 0x8c0dfb54, 0, 0, sp - 8);
}

/* The part after the argument check. Returns the value the original leaves in r9. */
static u32 load_object(u32 param_1, u32 param_2, u32 param_3, u32 sp)
{
    u32 sel = param_3;
    u32 result = 0;
    u32 matched = 0;
    u32 start;
    u32 ret;
    u32 key;
    u32 entry_key;
    u32 end;
    u32 size = 0;
    u32 a;

    if (param_3 != 0 && rd8(param_3) != 0) {
        call_8c067e88(param_1, param_2, param_3, param_2, param_3, sp);
    } else if (rd8(param_2) != 0) {
        sel = param_2;
    } else {
        return 0;
    }
    call_8c067e88(param_1, param_2, param_3, sp + 4, param_1, sp);
    call_regs(0x8c04c9d6, sp + 4, 0x8c0a0a4c, 0, sp);
    ret = call_regs(0x8c04ca6e, sp + 4, 0, 0, sp);
    ret = call_regs(0x8c04f7b0, ret, 0x8c0a0a4c, 0, sp);
    if (ret != 0) {
        report_error(sp, 4, 0x8c0a09e0, sp + 4);
        return 0;
    }

    sh4_set_r(8, 0);
    start = call_regs(0x8c04ead0, sp + 4, 0, 0, sp);
    if (start == 0) {
        sh4_set_r(8, 0);
        ret = call_regs(0x8c04d07a, sp + 4, 0, 0, sp);
        if (ret == 0) {
            report_error(sp, 2, 0x8c0a0a54, sp + 4);
        } else {
            report_error(sp, 1, 0x8c0a0a00, sp + 4);
        }
        return 0;
    }

    key = rd32(sel);
    end = rd32(0x8c0fc0bc) + start;
    wr32(sp, start);
    a = start;
    while (a < end) {
        entry_key = rd32(a);
        a += 4;
        size = rd32(a);
        a += 4;
        if (entry_key == key) {
            matched = 1;
            break;
        }
        a += size;
    }

    if (matched) {
        if (rd32(param_2 + 4) == 0) {
            ret = call_regs(0x8c04f0cc, size, 0, 0, sp);
            wr32(param_2 + 4, ret);
            if (ret != 0) {
                call_regs(0x8c04efa8, rd32(param_2 + 4), a, size, sp);
                wr32(param_2 + 8, size);
                result = 1;
            }
        } else if (size <= rd32(param_2 + 8)) {
            call_regs(0x8c04efa8, rd32(param_2 + 4), a, size, sp);
            result = 1;
        }
    }

    call_regs(0x8c04f102, rd32(sp), 0, 0, sp);
    return result;
}

u32 fn_8c05c994(u32 param_1, u32 param_2, u32 param_3)
{
    /* r15 after the prologue: entry 0x8cffe000, 7 saved words, then a 0x104 frame. */
    u32 sp = 0x8cffdee0;
    u32 r8_entry = sh4_r(8);
    u32 result = 0;

    /* Saved registers. The saved PR at 0x8cffe000-28 is not reachable through the runtime API. */
    wr32(0x8cffe000 - 4, sh4_r(13));
    wr32(0x8cffe000 - 8, sh4_r(12));
    wr32(0x8cffe000 - 12, sh4_r(11));
    wr32(0x8cffe000 - 16, sh4_r(10));
    wr32(0x8cffe000 - 20, sh4_r(9));
    wr32(0x8cffe000 - 24, r8_entry);

    if (param_1 == 0 || rd8(param_1) == 0 || param_2 == 0) {
        report_error(sp, 3, 0x8c0a0a1c, 0x8c0a0a38);
    } else {
        result = load_object(param_1, param_2, param_3, sp);
    }

    sh4_set_r(8, r8_entry);
    return result;
}
