#include "tc_rt.h"

static void call_8c042362(f32 fr4, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{r4, r5, r6, 0u}, {fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c042362u, &a);
}

static void call_8c042324(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{r4, r5, r6, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c042324u, &a);
}

static void call_8c0422dc(u32 r4)
{
    TcArgs a = {{r4, 0u, 0u, 0u}, {0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c0422dcu, &a);
}

static f32 call_8c042384(u32 r4)
{
    TcArgs a = {{r4, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_callf(0x8c042384u, &a);
}

static void call_8c0623bc(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{r4, r5, r6, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(0x8c0623bcu, &a);
}

u32 fn_8c042d16(u32 param_r4, s32 param_r5, s32 param_r6)
{
    u32 p4 = param_r4;
    u32 p5 = (u32)param_r5;
    u32 p6 = (u32)param_r6;
    /* r15 after the prologue (frame base). */
    u32 sp = 0x8cffdfbcu;
    f32 k0 = rdf32(0x8c042e70u);
    f32 ka = rdf32(0x8c042e78u);
    f32 kb = rdf32(0x8c042e7cu);
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    wr32(sp + 0x24u, rd32(p6 + 0x24u));
    wr32(sp + 0x28u, rd32(p6 + 0x28u));
    wr32(sp + 0x2cu, rd32(p6 + 0x2cu));
    wrf32(sp + 0x04u, 0.0f);
    wrf32(sp, k0);

    for (;;) {
        call_8c042362(rdf32(sp), sp + 0x18u, p6 + 0x3cu, p6 + 0x48u);
        call_8c042362(rdf32(sp), sp + 0x18u, p6 + 0x30u, sp + 0x18u);
        call_8c042362(rdf32(sp), sp + 0x18u, p6 + 0x24u, sp + 0x18u);
        call_8c042324(sp + 0x0cu, sp + 0x18u, sp + 0x24u);
        wrf32(sp + 0x08u, rdf32(sp + 0x04u));
        fr0 = call_8c042384(sp + 0x0cu);
        fr3 = rdf32(sp + 0x04u);
        fr3 = fr3 + fr0;
        wrf32(sp + 0x04u, fr3);
        fr2 = rdf32(p6 + 0x08u);

        if (fr2 > fr3) {
            /* LAB_8c042e36 */
            wr32(sp + 0x24u, rd32(sp + 0x18u));
            wr32(sp + 0x28u, rd32(sp + 0x1cu));
            wr32(sp + 0x2cu, rd32(sp + 0x20u));
            fr3 = k0;
            fr2 = rdf32(sp) + fr3;
            wrf32(sp, fr2);
            fr1 = kb;
            if (fr1 > fr2) {
                continue;
            }
            return 1u;
        }

        /* LAB_8c042da4 */
        fr0 = 1.0f;
        fr3 = rdf32(sp + 0x08u);
        fr2 = rdf32(p6 + 0x08u);
        fr1 = rdf32(sp + 0x04u);
        fr2 = fr2 - fr3;
        fr0 = -fr0;
        fr1 = fr1 - fr3;
        fr3 = rdf32(sp);
        fr4 = fr2;
        fr4 = fr4 / fr1;
        fr4 = fr4 + fr0;
        fr0 = k0;
        fr3 = fr0 * fr4 + fr3;
        wrf32(sp, fr3);
        fr4 = fr3;
        call_8c042362(fr4, p4, p6 + 0x3cu, p6 + 0x48u);
        call_8c042362(rdf32(sp), p4, p6 + 0x30u, p4);
        call_8c042362(rdf32(sp), p4, p6 + 0x24u, p4);
        call_8c0422dc(sp + 0x0cu);
        fr4 = rdf32(sp);
        fr3 = ka;
        fr4 = fr4 * fr3;
        call_8c042362(fr4, p5 + 0x18u, p6 + 0x3cu, p6 + 0x48u);
        fr3 = 1.0f;
        fr3 = fr3 + fr3;
        fr4 = rdf32(sp);
        fr4 = fr4 * fr3;
        call_8c042362(fr4, p5 + 0x18u, p6 + 0x30u, p5 + 0x18u);
        call_8c0623bc(p5, p5 + 0x18u, sp + 0x0cu);
        return 1u;
    }
}
