#include "tc_rt.h"

/* Prepares the argument block for a call: zero integer and float argument
 * registers, and load the callee stack words @(0..28,r15) from the frame. */
static void tc_setup(TcArgs *a, u32 frame)
{
    u32 i;

    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(frame + 4u * i);
    }
}

u32 fn_8c076324(s32 param_1)
{
    TcArgs a;
    u32 frame;
    u32 p;
    u32 aptr;
    u32 x;
    u32 y;
    u32 z;
    u32 f;
    u32 w0;
    u32 w4;
    u32 t;
    u32 tv;
    u32 h;
    u32 g;
    u32 ret;

    p = (u32)param_1;
    /* r15 after the prologue: 0x8cffe000 - 0x14 - 0x104 */
    frame = 0x8cffdee8u;

    /* prologue: mov.l r13,@-r15 */
    wr32(0x8cffe000u - 4u, p);

    aptr = rd32(p + 0x230u);
    if (aptr == 0u) {
        return 0u;
    }
    x = rd32(aptr + 0x10u);
    if ((s32)x < (s32)rd32(p + 0x20cu)) {
        return 0u;
    }
    y = rd32(p + 0x208u);
    z = rd32(p + 0x20cu);
    if ((s32)x >= (s32)(z + y)) {
        /* bit-1 path: X >= Y + Z */
        f = rd32(p + 0x21cu);
        if ((f & 1u) == 0u) {
            return 0u;
        }
        w0 = rd32(p + 0x240u);
        w4 = rd32(p + 0x244u);
        t = w0 + w4 * x;
        wr32(frame, t);
        tv = rd32(t);
        tc_setup(&a, frame);
        a.r[0] = p;
        a.r[1] = tv;
        a.r[2] = 0u;
        tc_call(0x8c0761f6u, &a);

        h = rd32(aptr);
        wr32(h + 0x18u, rd32(h + 0x18u) & 0xfffffdf8u);
        h = rd32(aptr);
        ret = rd32(h + 0x18u) | 0x800u;
        wr32(h + 0x18u, ret);
        return 1u;
    } else {
        /* bit-2 path: X < Y + Z */
        f = rd32(p + 0x21cu);
        if ((f & 2u) == 0u) {
            return 0u;
        }
        w0 = rd32(p + 0x240u);
        w4 = rd32(p + 0x244u);
        t = w0 + w4 * x;
        tv = rd32(t) + 1u;
        tc_setup(&a, frame);
        a.r[0] = p + 0x240u;
        a.r[1] = t;
        a.r[2] = x;
        a.rlo[0] = frame + 4u;
        a.rlo[1] = tv;
        tc_call(0x8c067e88u, &a);

        tc_setup(&a, frame);
        a.r[0] = frame + 4u;
        ret = tc_call(0x8c068320u, &a);
        wr8(frame + 4u + ret - 1u, 0u);

        tc_setup(&a, frame);
        a.r[0] = frame + 4u;
        tc_call(0x8c04d170u, &a);

        tc_setup(&a, frame);
        a.r[0] = frame + 4u;
        a.r[1] = 0x100u;
        g = rd32(0x8c0a758cu);
        if (g == 0u) {
            tc_call(0x8c06ee38u, &a);
        } else {
            tc_call(0x8c04d8bcu, &a);
        }

        /* LAB_8c0763f0 */
        tc_setup(&a, frame);
        a.r[0] = frame + 4u;
        ret = tc_call(0x8c068320u, &a);
        if (ret > 3u) {
            tc_setup(&a, frame);
            a.r[0] = frame + 4u;
            ret = tc_call(0x8c068320u, &a);
            if (rd8(frame + 4u + ret - 1u) != 0x5cu) {
                tc_setup(&a, frame);
                a.r[0] = frame + 4u;
                a.r[1] = 0x8c0a2784u;
                tc_call(0x8c0682e4u, &a);
            }
        }

        /* LAB_8c076414 */
        tc_setup(&a, frame);
        a.r[0] = p;
        a.r[1] = frame + 4u;
        a.r[2] = 0u;
        tc_call(0x8c0761f6u, &a);

        h = rd32(aptr);
        wr32(h + 0x18u, rd32(h + 0x18u) & 0xfffffdf8u);
        h = rd32(aptr);
        ret = rd32(h + 0x18u) | 0x800u;
        wr32(h + 0x18u, ret);
        return 1u;
    }
}
