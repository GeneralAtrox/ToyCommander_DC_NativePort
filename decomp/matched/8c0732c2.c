#include "tc_rt.h"

/* SH-4 shad: shift left for a non-negative count, arithmetic shift right for a negative one.
 * A negative count with (-count & 31) == 0 shifts by 32 (sign fill). */
static u32 shad_op(u32 val, u32 cnt)
{
    u32 n;
    if ((s32)cnt >= 0) {
        return val << (cnt & 31u);
    }
    n = (0u - cnt) & 31u;
    if (n == 0u) {
        return ((s32)val < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)val) >> n);
}

static u32 call_073138(u32 arg)
{
    TcArgs a = {0};
    a.r[0] = arg;
    return tc_call(0x8c073138u, &a);
}

static u32 call_073150(u32 arg)
{
    TcArgs a = {0};
    a.r[0] = arg;
    return tc_call(0x8c073150u, &a);
}

static u32 call_067c64(u32 r0v, u32 r1v)
{
    TcArgs a = {0};
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    return tc_call(0x8c067c64u, &a);
}

static void call_04efa8(u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs a = {0};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    (void)tc_call(0x8c04efa8u, &a);
}

void fn_8c0732c2(u32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11)
{
    const u32 sp = 0x8cffe000u;
    const u32 frame = sp - 0x48u;
    u32 r2v;
    u32 r3v;
    u32 r4v;
    u32 r5v;
    u32 r6v;
    u32 r0v;
    u32 r1v;
    u32 r8v;
    u32 r9v;
    u32 r10v;
    u32 r11v;
    u32 r12v;
    u32 r13v;
    u32 ret;

    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)param_10;
    (void)param_11;

    /* prologue: push r13, r12, r11, r10, r9, r8, PR */
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wr32(sp - 16u, sh4_r(10));
    wr32(sp - 20u, sh4_r(9));
    wr32(sp - 24u, sh4_r(8));
    wr32(sp - 28u, 0u);

    wr32(frame + 0x8u, (u32)param_1);
    wr32(frame + 0x14u, (u32)param_2);
    wr32(frame + 0x4u, (u32)param_3);
    wr32(frame + 0x10u, (u32)param_4);

    r3v = rd32(frame + 0x50u);
    r3v = (r3v + 7u) >> 3;
    wr32(frame + 0xcu, r3v);

    r11v = call_073138(rd32(frame + 0x60u));
    r13v = call_073138(rd32(frame + 0x54u));
    r12v = call_073138(rd32(frame + 0x58u));
    r10v = call_073138(rd32(frame + 0x5cu));

    ret = call_073150(rd32(frame + 0x60u));
    wr32(frame + 0x24u, ret);
    ret = call_073150(rd32(frame + 0x54u));
    wr32(frame + 0x1cu, ret);
    ret = call_073150(rd32(frame + 0x58u));
    wr32(frame + 0x20u, ret);
    ret = call_073150(rd32(frame + 0x5cu));
    wr32(frame + 0x18u, ret);

    /* outer loop: while (frame[0x4c] > 0) */
    for (;;) {
        r3v = rd32(frame + 0x4cu);
        if (!((s32)r3v > 0)) {
            break;
        }

        r2v = rd32(frame + 0x8u);
        wr32(frame + 0x28u, r2v);
        r9v = rd32(frame + 0x4u);
        r8v = rd32(frame + 0x48u);

        /* inner loop: while (r8 > 0) */
        while ((s32)r8v > 0) {
            call_04efa8(frame, r9v, rd32(frame + 0xcu));

            r2v = rd32(frame + 0xcu);
            r4v = rd32(frame + 0x60u);
            r3v = rd32(frame + 0u);
            r9v += r2v;
            r4v &= r3v;
            /* both sign paths of the original compute shad(r4, r11) */
            r5v = shad_op(r4v, r11v);
            r1v = (r5v << 8) - r5v;
            r0v = rd32(frame + 0x24u);
            r4v = call_067c64(r0v, r1v);

            r4v = r4v << 16;
            r5v = rd32(frame + 0x54u);
            r3v = rd32(frame + 0u);
            r4v = r4v << 8;
            r5v &= r3v;
            r6v = shad_op(r5v, r13v);
            r1v = (r6v << 8) - r6v;
            r0v = rd32(frame + 0x1cu);
            ret = call_067c64(r0v, r1v);

            ret = ret << 16;
            r3v = rd32(frame + 0u);
            r4v |= ret;

            r5v = rd32(frame + 0x58u);
            r5v &= r3v;
            r6v = shad_op(r5v, r12v);
            r1v = (r6v << 8) - r6v;
            r0v = rd32(frame + 0x20u);
            ret = call_067c64(r0v, r1v);

            ret = ret << 8;
            r3v = rd32(frame + 0u);
            r4v |= ret;

            r5v = rd32(frame + 0x5cu);
            r5v &= r3v;
            r6v = shad_op(r5v, r10v);
            r1v = (r6v << 8) - r6v;
            r0v = rd32(frame + 0x18u);
            ret = call_067c64(r0v, r1v);

            r3v = rd32(frame + 0x28u);
            r4v |= ret;
            r8v = r8v - 1u;
            r3v = r3v + 4u;
            wr32(frame + 0x28u, r3v);
            wr32(r3v - 4u, r4v);
        }

        /* end of outer body */
        r2v = rd32(frame + 0x4u);
        r3v = rd32(frame + 0x10u);
        r2v = r2v + r3v;
        wr32(frame + 0x4u, r2v);
        r1v = rd32(frame + 0x14u);
        r3v = rd32(frame + 0x8u);
        r1v = r1v << 2;
        r3v = r3v + r1v;
        wr32(frame + 0x8u, r3v);
        r1v = rd32(frame + 0x4cu);
        r1v = r1v - 1u;
        wr32(frame + 0x4cu, r1v);
    }

    /* epilogue: the pops only restore registers and PR; nothing observable remains */
}
