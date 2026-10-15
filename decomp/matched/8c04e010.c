#include "tc_rt.h"

/* Calls a callee that takes its arguments in r4..r6. */
static u32 call_r456(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(target, &a);
}

/* Calls an SHC helper that takes its inputs in r0 and r1 (plus r4). */
static u32 call_r0r1(u32 target, u32 r4, u32 r0, u32 r1)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    return tc_call(target, &a);
}

/* bsr 0x8c04df58: this callee reads r8. */
static void call_df58(u32 r8)
{
    TcArgs a = {0};

    sh4_set_r(8, r8);
    (void)tc_call(0x8c04df58u, &a);
}

/* Exit path at 0x8c04e294: call 0x8c04f102 with the word at frame+8, then return result. */
static u32 cleanup(u32 sp, u32 result)
{
    (void)call_r456(0x8c04f102u, rd32(sp + 8), 0, 0);
    return result;
}

u32 fn_8c04e010(u32 param_1)
{
    /* r15 after the prologue: entry 0x8cffe000, minus the 7 pushed longwords (28 bytes)
       and the 0x120-byte frame. The pushed PR slot is not written: PR is not readable here. */
    const u32 sp = 0x8cffdec4u;
    u32 r8_entry = sh4_r(8);
    u32 ret0;
    u32 ret1;
    u32 ret2;
    u32 ret3;
    u32 ret4;
    u32 r11;
    u32 n;
    u32 i;
    u32 k;
    u32 item;
    u32 arr;
    u32 v;
    s16 t;

    if (param_1 == 0 || rd8(param_1) == 0) {
        return 0;
    }

    call_df58(r8_entry);
    (void)call_r0r1(0x8c067e88u, param_1, 0x8c0dfa3cu, param_1);
    (void)call_r456(0x8c04c9d6u, 0x8c0dfa3cu, 0x8c0a022cu, 0);
    (void)call_r0r1(0x8c067e88u, 0x8c0dfa3cu, sp + 0x20, param_1);
    (void)call_r456(0x8c04c994u, sp + 0x20, 0x8c0a0234u, 0);

    sh4_set_r(8, r8_entry);
    ret0 = call_r456(0x8c04ead0u, sp + 0x20, 0, 0);
    wr32(sp + 8, ret0);
    if (ret0 == 0) {
        return 0;
    }

    sh4_set_r(8, r8_entry);
    ret1 = call_r456(0x8c04cf18u, 0x8c0dfa3cu, 0, 0);
    wr32(0x8c0dfb4cu, ret1);
    if (ret1 == 0) {
        return cleanup(sp, 0);
    }

    (void)call_r456(0x8c04cfacu, ret1, sp + 0xc, 4);
    n = ((rd32(sp + 0xc) >> 2) & 0xffffu) - 1u;
    wr32(0x8c0dfb48u, n);
    ret2 = call_r456(0x8c04f0ccu, n << 2, 0, 0);
    wr32(0x8c0dfb44u, ret2);
    if (ret2 == 0) {
        return cleanup(sp, 0);
    }

    wr32(sp + 4, 0);
    wr32(sp, 0);
    r11 = rd32(0x8c0dfb4cu);
    if (rd32(0x8c0a7588u) != 0) {
        (void)call_r456(0x8c06e66eu, r11, rd32(sp), rd32(sp + 4));
    } else if (rd32(0x8c0a758cu) != 0) {
        (void)call_r456(0x8c04db8cu, r11, 0, 0);
    } else {
        (void)call_r456(0x8c04f89cu, r11, 0, 0);
    }

    (void)call_r456(0x8c04cfacu, rd32(0x8c0dfb4cu), rd32(0x8c0dfb44u), rd32(0x8c0dfb48u) << 2);
    ret3 = call_r456(0x8c06e6f0u, rd32(sp + 8), 0x8c0a023cu, 1000);
    wr32(0x8c0dfb3cu, ret3);
    if (ret3 == 0) {
        call_df58(r8_entry);
        return cleanup(sp, 0);
    }

    ret4 = call_r456(0x8c04f0ccu, rd32(ret3 + 8) << 3, 0, 0);
    wr32(0x8c0dfb40u, ret4);
    if (ret4 == 0) {
        call_df58(r8_entry);
        return cleanup(sp, 0);
    }

    wr32(sp, ret4);
    wr32(sp + 0x10, 0);
    (void)call_r456(0x8c04eed8u, ret4, rd32(rd32(0x8c0dfb3cu) + 8) << 3, 0);

    /* The original keeps the loop index in r8 (restored at exit, so it is local here). */
    i = 0;
    while (i < rd32(rd32(0x8c0dfb3cu) + 8)) {
        arr = rd32(rd32(0x8c0dfb3cu) + 4);
        item = rd32(arr + i * 4);
        (void)call_r456(0x8c04f77cu, item, 0, 0);

        if (((s8)rd8(item) == 0x23 && call_r456(0x8c068330u, item, 0x8c0a0240u, 6) != 0) ||
            (s8)rd8(item) <= 0x20) {
            wr32(rd32(rd32(0x8c0dfb3cu) + 4) + i * 4, 0);
        } else {
            wr32(sp + 4, 0);
            k = rd32(sp + 0x10);
            wr32(sp + 0x10, k + 1);
            v = rd32(rd32(0x8c0dfb44u) + k * 4);
            r11 = rd32(0x8c0dfb4cu);
            if (rd32(0x8c0a7588u) != 0) {
                (void)call_r456(0x8c06e66eu, r11, v, rd32(sp + 4));
            } else if (rd32(0x8c0a758cu) != 0) {
                (void)call_r456(0x8c04db8cu, r11, v, 0);
            } else {
                (void)call_r456(0x8c04f89cu, r11, v, 0);
            }

            (void)call_r456(0x8c04cfacu, rd32(0x8c0dfb4cu), sp + 0x14, 12);
            t = (s16)rd16(sp + 0x1c);
            if (t == 0 || t == 1 || t == 2) {
                wr32(rd32(sp) + 4, rd32(sp + 0x14));
            }
            wr32(sp, rd32(sp) + 8);
        }
        i++;
    }

    wr32(0x8c0dfa38u, 1);
    return cleanup(sp, 1);
}
