#include "tc_rt.h"

/* Calls that take their arguments in r4..r6 (or r0/r1 for fn_8c067e88). */

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = { { r4, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

static u32 call_r4_r5_r6(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

/* fn_8c067e88 reads r0 and r1 (SHC-style helper arguments). */
static void call_8c067e88(u32 r0, u32 r1)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { r0, r1, 0, 0 } };
    tc_call(0x8c067e88, &a);
}

u32 fn_8c05650e(u32 param_1, u32 param_2)
{
    u32 sp = 0x8cffdee0;      /* r15 after the prologue: 0x8cffe000 - 0x120 */
    u32 buf = sp + 4;         /* r13 after "add #4,r13" */
    u32 r8_entry = sh4_r(8);
    u32 r8 = r8_entry;
    u32 ret;
    u32 result;

    wr32(sp, param_2);
    if (param_1 == 0) {
        return 0;
    }
    if (rd8(param_1) == 0) {
        return 0;
    }
    if (rd32(0x8c0fce00) != 0) {
        return call_r4_r5_r6(0x8c06e9b0, 0x8c0a784c, param_1, rd32(sp));
    }

    if (rd32(0x8c0a7870) != 0) {
        call_8c067e88(buf, param_1);
        r8 = 0x8c0a07a8;      /* ".PVR" */
        call_r4_r5(0x8c04c994, buf, r8);
        sh4_set_r(8, r8);
        if (call_r4(0x8c04d07a, buf) != 0) goto done;

        call_8c067e88(buf, 0x8c0dff76);
        ret = call_r4(0x8c04ca24, param_1);
        call_r4_r5(0x8c0682e4, buf, ret);
        call_r4_r5(0x8c04c994, buf, r8);
        sh4_set_r(8, r8);
        if (call_r4(0x8c04d07a, buf) != 0) goto done;

        call_8c067e88(buf, 0x8c0a75a0);
        call_r4_r5(0x8c0682e4, buf, 0x8c0a07b0);   /* "Images\" */
        ret = call_r4(0x8c04ca24, param_1);
        call_r4_r5(0x8c0682e4, buf, ret);
        call_r4_r5(0x8c04c994, buf, r8);
        sh4_set_r(8, r8);
        if (call_r4(0x8c04d07a, buf) != 0) goto done;
    }

    call_8c067e88(buf, param_1);
    sh4_set_r(8, r8);
    if (call_r4(0x8c04d07a, buf) != 0) goto done;

    call_8c067e88(buf, 0x8c0dff76);
    ret = call_r4(0x8c04ca3c, param_1);
    call_r4_r5(0x8c0682e4, buf, ret);
    sh4_set_r(8, r8);
    if (call_r4(0x8c04d07a, buf) != 0) goto done;

    call_8c067e88(buf, 0x8c0a75a0);
    call_r4_r5(0x8c0682e4, buf, 0x8c0a07b0);   /* "Images\" */
    ret = call_r4(0x8c04ca3c, param_1);
    call_r4_r5(0x8c0682e4, buf, ret);

done:
    result = call_r4_r5_r6(0x8c06e9b0, 0x8c0a784c, buf, rd32(sp));
    sh4_set_r(8, r8_entry);
    return result;
}
