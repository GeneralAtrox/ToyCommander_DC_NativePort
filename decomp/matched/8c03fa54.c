#include "tc_rt.h"

/* Argument block for a call: r4..r7 and fr4..fr7 (fr8..fr11 are not used by any callee here). */
static TcArgs targs(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, 0.0f, 0.0f, 0.0f, 0.0f } };
    return a;
}

void fn_8c03fa54(s32 param_1)
{
    /* r15 after the prologue and the 0xf8 frame allocation. Saved r11-r13 and PR are not modelled. */
    u32 sp = 0x8cffdef8u;
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r11, r12, r13;
    f32 fr0, fr3, fr4, fr5, fr6, fr7, fr8, fr9;
    TcArgs a;

    r12 = (u32)param_1;
    r3 = 0x8c0fc3c8u;
    r2 = sp + 0x1cu;
    r0 = rd32(r3 + 4u);
    r4 = r3 + 8u;
    r1 = rd32(r3);
    r5 = r3;
    wr32(r2, r1);
    wr32(r2 + 4u, r0);
    r7 = sp + 0x64u;
    r1 = rd32(r3 + 8u);
    wr32(r2 + 8u, r1);
    fr4 = rdf32(0x8c03fb1cu);
    wrf32(r5, fr4);
    r5 = r7;
    wrf32(r4, fr4);
    r5 = r7 + 8u;
    r4 = r4 - 4u;
    wrf32(r4, fr4);

    r4 = rd32(r12 + 0x84u);
    r11 = rd32(r4 + 0x108u);
    r4 = rd32(0x8c0c78a0u);
    r6 = r11 + 0x24u;
    r4 = rd32(r4 + 0x7cu);
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr8 = fr8 - fr7;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);

    r4 = rd32(0x8c0c78a0u);
    r2 = rd32(r4 + 0x78u);
    if (r2 == 0u) {
        r3 = r4 + 0x80u;
        r2 = rd32(r11);
        r1 = rd32(r11 + 4u);
        wr32(r3, r2);
        wr32(r3 + 4u, r1);
        r2 = rd32(r11 + 8u);
        r1 = rd32(r11 + 0xcu);
        wr32(r3 + 8u, r2);
        wr32(r3 + 0xcu, r1);
        r2 = rd32(r11 + 0x10u);
        r1 = rd32(r11 + 0x14u);
        wr32(r3 + 0x10u, r2);
        wr32(r3 + 0x14u, r1);
        r2 = rd32(r11 + 0x18u);
        r1 = rd32(r11 + 0x1cu);
        wr32(r3 + 0x18u, r2);
        wr32(r3 + 0x1cu, r1);
        r2 = rd32(r11 + 0x20u);
        wr32(r3 + 0x20u, r2);
        r2 = 1u;
        r3 = rd32(0x8c0c78a0u);
        wr32(r3 + 0x78u, r2);
    }

    /* LAB_8c03faf0 */
    a = targs(sp + 0x64u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr3 = rdf32(0x8c03fb28u);
    if (fr3 > fr0) {
        /* LAB_8c03fb00 */
        r5 = rd32(0x8c0c78a0u) + 0x80u;
        fr4 = rdf32(0x8c03fb2cu);
        r6 = r11;
    } else {
        /* LAB_8c03fb30 */
        r4 = rd32(0x8c0c78a0u);
        r4 = rd32(r4 + 0x7cu);
        r6 = r12 + 0x1a8u;
        r7 = sp + 0x64u;
        r5 = r7;
        fr8 = rdf32(r4);
        r4 = r4 + 4u;
        r5 = r7 + 8u;
        fr6 = rdf32(r6);
        r6 = r6 + 4u;
        fr9 = rdf32(r4);
        r4 = r4 + 4u;
        fr7 = rdf32(r6);
        r6 = r6 + 4u;
        fr8 = fr8 - fr6;
        fr5 = rdf32(r4);
        r4 = sp;
        fr4 = rdf32(r6);
        fr9 = fr9 - fr7;
        fr5 = fr5 - fr4;
        wrf32(r5, fr5);
        r5 = r5 - 4u;
        wrf32(r5, fr9);
        r5 = sp;
        wrf32(r7, fr8);
        a = targs(sp + 0x64u, sp + 0x64u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        tc_call(0x8c0612f4u, &a);

        r5 = sp + 0x70u;
        fr4 = rdf32(r11 + 0x1cu);
        fr5 = rdf32(r11 + 0x10u);
        r4 = sp + 0x78u;
        fr6 = rdf32(r11 + 4u);
        wrf32(r4, fr4);
        r4 = r4 - 4u;
        wrf32(r4, fr5);
        r6 = sp + 0x70u;
        wrf32(r5, fr6);
        a = targs(sp + 0xacu, sp + 0x64u, sp + 0x70u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        tc_call(0x8c0623bcu, &a);

        a = targs(sp + 0xacu, sp + 0xacu, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        tc_call(0x8c062e1eu, &a);

        r5 = rd32(0x8c0c78a0u) + 0x80u;
        fr4 = rdf32(0x8c03fcc8u);
        r6 = sp + 0xacu;
    }

    /* LAB_8c03fbaa */
    a = targs(sp + 0xacu, r5, r6, 0u, fr4, fr5, 0.0f, fr7);
    tc_call(0x8c063f34u, &a);

    r3 = rd32(0x8c0c78a0u) + 0x80u;
    r1 = rd32(sp + 0xacu);
    r0 = rd32(sp + 0xb0u);
    r5 = sp + 0xd0u;
    wr32(r3, r1);
    r4 = r5;
    wr32(r3 + 4u, r0);
    r4 = sp + 0xd8u;
    r1 = rd32(sp + 0xb4u);
    r0 = rd32(sp + 0xb8u);
    wr32(r3 + 8u, r1);
    wr32(r3 + 0xcu, r0);
    r1 = rd32(sp + 0xbcu);
    r0 = rd32(sp + 0xc0u);
    wr32(r3 + 0x10u, r1);
    fr4 = 0.0f;
    wr32(r3 + 0x14u, r0);
    r1 = rd32(sp + 0xc4u);
    r0 = rd32(sp + 0xc8u);
    wr32(r3 + 0x18u, r1);
    wr32(r3 + 0x1cu, r0);
    r1 = rd32(sp + 0xccu);
    wr32(r3 + 0x20u, r1);
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 = r4 - 4u;
    wrf32(r4, fr4);

    a = targs(r12 + 0x184u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    (void)tc_callf(0x8c0613ccu, &a);

    fr6 = rdf32(0x8c03fcd4u);
    fr5 = 0.0f;
    fr4 = 0.0f;
    a = targs(0u, 0u, 0u, 0u, fr4, fr5, fr6, 0.0f);
    (void)tc_callf(0x8c061be4u, &a);

    a = targs(sp + 0x7cu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c0614e0u, &a);

    a = targs(r12 + 0x38u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c060f04u, &a);

    a = targs(sp + 0x7cu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c0610f6u, &a);

    a = targs(0x40000001u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    r0 = tc_call(0x8c040f38u, &a);
    wr32(sp + 0xe0u, r0);
    wr32(sp + 0xe8u, 0u);
    wr32(sp + 0xe4u, 0u);
    wr32(sp + 0xdcu, 6u);

    a = targs(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c053f54u, &a);

    a = targs(sp + 0x34u, 0x2000u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c0624b6u, &a);

    wrf32(sp + 0x58u, 0.0f);
    wrf32(sp + 0x60u, 0.0f);
    wrf32(sp + 0x5cu, 0.0f);
    fr4 = 1.0f;
    fr5 = fr4;
    wrf32(sp + 0x28u, fr5);
    wrf32(sp + 0x30u, fr5);
    wrf32(sp + 0x2cu, fr5);
    wrf32(sp + 0x14u, fr4);
    wrf32(sp + 0x10u, fr4);
    wrf32(sp + 4u, fr4);
    wrf32(sp + 0x18u, fr4);
    wr32(sp, sp + 0x28u);
    wr32(sp + 0xcu, 0x80000001u);
    wr32(sp + 8u, sp + 0x34u);

    r13 = 0x8c0d62bcu;
    a = targs(r13, 0x100u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c04eed8u, &a);

    r3 = rd32(sp + 8u);
    r2 = rd32(r3);
    /* bra LAB_8c03fd04 */
    r1 = rd32(r3 + 4u);
    wr32(r13, r2);
    wr32(r13 + 4u, r1);
    r1 = rd32(r3 + 0xcu);
    r2 = rd32(r3 + 8u);
    wr32(r13 + 8u, r2);
    wr32(r13 + 0xcu, r1);
    r1 = rd32(r3 + 0x14u);
    r2 = rd32(r3 + 0x10u);
    wr32(r13 + 0x10u, r2);
    wr32(r13 + 0x14u, r1);
    r1 = rd32(r3 + 0x1cu);
    r2 = rd32(r3 + 0x18u);
    wr32(r13 + 0x18u, r2);
    wr32(r13 + 0x1cu, r1);
    r1 = rd32(r3 + 0x24u);
    r2 = rd32(r3 + 0x20u);
    wr32(r13 + 0x20u, r2);
    wr32(r13 + 0x24u, r1);
    r1 = rd32(r3 + 0x2cu);
    r2 = rd32(r3 + 0x28u);
    wr32(r13 + 0x28u, r2);
    wr32(r13 + 0x2cu, r1);
    r0 = rd32(sp + 0xcu);
    wr32(r13 + 0x30u, r0);
    r3 = rd32(sp);
    r2 = rd32(r3);
    r1 = rd32(r3 + 4u);
    wr32(r13 + 0x34u, r2);
    wr32(r13 + 0x38u, r1);
    r2 = rd32(r3 + 8u);
    wr32(r13 + 0x3cu, r2);

    fr5 = rdf32(sp + 0x14u);
    fr4 = rdf32(sp + 0x10u);
    a = targs(r13, 0u, 0u, 0u, fr4, fr5, 0.0f, 0.0f);
    tc_call(0x8c053e9cu, &a);

    fr5 = rdf32(sp + 4u);
    fr4 = rdf32(sp + 0x18u);
    a = targs(r13, 0u, 0u, 0u, fr4, fr5, 0.0f, 0.0f);
    tc_call(0x8c053f06u, &a);

    a = targs(r13, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c053f18u, &a);

    a = targs(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c05b410u, &a);

    a = targs(sp + 0xacu, 0u, 5u, 0u, 0.0f, fr5, 0.0f, 0.0f);
    tc_call(0x8c05ba5au, &a);

    a = targs(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c05b41au, &a);

    a = targs(sp + 0xacu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c05d42cu, &a);

    a = targs(0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c053f54u, &a);

    a = targs(r12 + 0xcu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c060f04u, &a);

    a = targs(r12 + 0x184u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c0610f6u, &a);

    r2 = sp + 0x1cu;
    r1 = rd32(r2);
    r3 = 0x8c0fc3c8u;
    r0 = rd32(r2 + 4u);
    wr32(r3, r1);
    wr32(r3 + 4u, r0);
    r1 = rd32(r2 + 8u);
    wr32(r3 + 8u, r1);
}
