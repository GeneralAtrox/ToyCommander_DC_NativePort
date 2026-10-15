#include "tc_rt.h"

/* Calls 0x8c082c0c with fr4 = a4, fr5 = a5, r4 = r4v (other argument registers not compared). */
static f32 call_fr45(u32 target, u32 r4v, f32 a4, f32 a5)
{
    TcArgs args = {
        { r4v, 0u, 0u, 0u },
        { a4, a5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };
    return tc_callf(target, &args);
}

void fn_8c075344(u32 param_r4, f32 param_fr4)
{
    /* Frame base: r15 at entry is 0x8cffe000; the function subtracts 6 pushes (24) + 0x1c = 0x34. */
    const u32 fb = 0x8cffdfccu;
    const u32 p = param_r4;
    f32 fr4 = param_fr4;   /* loop-carried: the default switch case leaves fr4 unchanged */
    f32 l0 = 0.0f;         /* frame+0  */
    f32 l4 = 0.0f;         /* frame+4  */
    f32 l8 = 0.0f;         /* frame+8  */
    f32 l12 = 0.0f;        /* frame+12 */
    f32 l16 = 0.0f;        /* frame+16 */
    f32 l20 = 0.0f;        /* frame+20 */
    f32 l24 = 0.0f;        /* frame+24 */
    f32 t = 0.0f;
    f32 a4 = 0.0f;
    f32 a5 = 0.0f;
    f32 ret = 0.0f;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r13 = 0u;
    u32 mode = 0u;

    /* 0x8c075354 .. 0x8c07537a */
    l4 = rdf32(p + 0x18u);
    wrf32(fb + 4u, l4);
    l12 = rdf32(p + 0x14u);
    wrf32(fb + 0xcu, l12);
    r9 = p + 0x1cu;

    if (!(l4 > 0.0f)) {
        l4 = rdf32(0x8c075430u);
        wrf32(fb + 4u, l4);
    }

    /* LAB_8c07537a */
    if (l4 > l12) {
        l12 = l4 + 1.0f;
        wrf32(fb + 0xcu, l12);
    }

    /* LAB_8c07538e */
    l8 = rdf32(p + 8u);
    wrf32(fb + 8u, l8);
    if (0.0f > l8) {
        l8 = 1.0f;
        wrf32(fb + 8u, l8);
    }

    /* LAB_8c0753a8 */
    l0 = 0.0f;
    wrf32(fb + 0u, l0);
    l20 = rdf32(0x8c075434u);
    wrf32(fb + 0x14u, l20);
    r10 = (u32)(s32)(s16)rd16(0x8c07542cu);
    r11 = 0u;
    l24 = l12 - l4;
    wrf32(fb + 0x18u, l24);
    r13 = rd32(0x8c075438u);

    /* LAB_8c0753c6 loop */
    do {
        if (l4 > l0) {
            fr4 = l8;
        } else if (l0 > l12) {
            fr4 = 0.0f;
        } else {
            l16 = l8 * l0;
            wrf32(fb + 0x10u, l16);
            mode = rd32(p);
            if (mode == 0u) {
                fr4 = 0.0f;
            } else if (mode == 1u) {
                t = (l0 - l4) / l24;
                fr4 = 1.0f - t;
                fr4 = fr4 * l8;
            } else if (mode == 2u) {
                a4 = rdf32(0x8c07543cu);
                a5 = l16;
                ret = call_fr45(r13, p, a4, a5);
                fr4 = 1.0f / ret;
            } else if (mode == 3u) {
                a4 = rdf32(0x8c07548cu);
                a5 = l16;
                ret = call_fr45(r13, p, a4, a5);
                a5 = 1.0f;
                a5 = a5 + a5;
                a4 = ret;
                ret = call_fr45(r13, p, a4, a5);
                fr4 = 1.0f / ret;
            } else {
                /* default: fr4 unchanged */
            }

            /* LAB_8c075458: clamp fr4 to [0, 1]; only the switch path reaches here */
            if (fr4 > 1.0f) {
                fr4 = 1.0f;
            }
            if (0.0f > fr4) {
                fr4 = 0.0f;
            }
        }

        /* LAB_8c075468 */
        wrf32(r9, fr4);
        r11 = r11 + 1u;
        l0 = l0 + l20;
        r9 = r9 + 4u;
        wrf32(fb + 0u, l0);
    } while (!((s32)r11 >= (s32)r10));
}
