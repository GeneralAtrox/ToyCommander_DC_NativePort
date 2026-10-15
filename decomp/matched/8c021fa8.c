#include "tc_rt.h"

/* Fills the argument block for a call: r4/r5 as given, fr4..fr11 zero,
 * and the stack words at sp+0..sp+28 as the callee's stack arguments. */
static void fill_args(TcArgs *a, u32 sp, u32 r4, u32 r5)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = 0;
    a->r[3] = 0;
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(sp + 4 * i);
    }
}

static u32 call_r(u32 target, u32 sp, u32 r4, u32 r5)
{
    TcArgs a;

    fill_args(&a, sp, r4, r5);
    return tc_call(target, &a);
}

/* Copies the 6-byte string at src (4 bytes, then 2 bytes) to dst. */
static void copy_str6(u32 dst, u32 src)
{
    wr32(dst, rd32(src));
    wr16(dst + 4, rd16(src + 4));
}

s32 fn_8c021fa8(u32 param_1)
{
    /* r15 after the six pushes (-0x18) and the frame adjust (-0x104). */
    u32 sp = 0x8cffe000u - 0x11cu;
    u32 ret = 0;
    u32 base;
    u32 n;
    u32 sel;

    wr32(sp, param_1);
    if (rd32(0x8c0df500u) == 0) {
        call_r(0x8c04f4ecu, sp, 0, 0);
        call_r(0x8c0109e2u, sp, 0, 0);
        call_r(0x8c026f80u, sp, 0, 0);

        n = (rd32(0x8c0d644cu) + 3u) & 0xfffffffcu;
        call_r(0x8c04c088u, sp, n, rd32(0x8c0d6450u) - n);

        base = 0x8c0c73d8u;
        n = (rd32(base + 0xccu) + 3u) & 0xfffffffcu;
        call_r(0x8c04c088u, sp, n, rd32(base + 0xd0u));

        n = (rd32(base + 0xd8u) + 3u) & 0xfffffffcu;
        call_r(0x8c04c088u, sp, n, rd32(base + 0xe0u));

        if (rd32(0x8c0a7790u) == 0) {
            copy_str6(sp + 4, 0x8c09f6ecu);
        } else {
            copy_str6(sp + 4, 0x8c09f6f4u);
        }
        call_r(0x8c057ac0u, sp, 0, 0);

        sel = rd32(sp);
        if (sel == 0) {
            call_r(0x8c04176cu, sp, 0, 0);
            call_r(0x8c0682e4u, sp, sp + 4, 0x8c09f6fcu);
            ret = call_r(0x8c04c6f8u, sp, sp + 4, 0);
            if (ret != 0) {
                call_r(0x8c041602u, sp, 0, 0);
            }
        } else if (sel == 1) {
            call_r(0x8c0682e4u, sp, sp + 4, 0x8c09f70cu);
            ret = call_r(0x8c04c6f8u, sp, sp + 4, 0);
            if (ret != 0) {
                call_r(0x8c041602u, sp, 0, 0);
            }
        } else if (sel == 2) {
            call_r(0x8c04176cu, sp, 0, 0);
            call_r(0x8c0682e4u, sp, sp + 4, 0x8c09f71cu);
            ret = call_r(0x8c04c6f8u, sp, sp + 4, 0);
            call_r(0x8c041602u, sp, 0, 0);
        }

        call_r(0x8c04c080u, sp, 0, 0);
        call_r(0x8c04f50cu, sp, 0, 0);
    }
    return (s32)ret;
}
