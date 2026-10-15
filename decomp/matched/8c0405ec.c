#include "tc_rt.h"

static void call_0553fc(u32 r4)
{
    TcArgs a = { { r4 }, { 0 }, { 0 } };
    tc_call(0x8c0553fc, &a);
}

static u32 call_017c(u32 r4, u32 r5, f32 fr4)
{
    TcArgs a = { { r4, r5 }, { fr4 }, { 0 } };
    return tc_call(0x8c04017c, &a);
}

static void call_061f60(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5 }, { 0 }, { 0 } };
    tc_call(0x8c061f60, &a);
}

static void call_063198(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6 }, { 0 }, { 0 } };
    tc_call(0x8c063198, &a);
}

static void call_015ea0(u32 r4, f32 fr4, f32 fr5)
{
    TcArgs a = { { r4 }, { fr4, fr5 }, { 0 } };
    tc_call(0x8c015ea0, &a);
}

static void call_054adc(u32 r4, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a = { { r4 }, { fr4, fr5, fr6, fr7 }, { 0 } };
    tc_call(0x8c054adc, &a);
}

void fn_8c0405ec(u32 param_r4)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 7 words (0x1c) and does add #-0x6c,
       so the frame base is 0x88 below entry. Locals and callee buffers live in guest memory. */
    u32 sp = 0x8cffe000u - 0x88u;
    u32 r12 = param_r4;
    u32 r13 = 0x8c0d5904u;
    u32 counter = 0u;
    u32 t = 0u;
    u32 p = 0u;
    u32 s = 0u;
    u32 p2 = 0u;
    u32 q = 0u;
    u32 ad = 0u;
    u32 va = 0u;
    u32 vb = 0u;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;

    /* 0x8c0405fe..0x8c04060c, 0x8c040610 */
    t = rd32(r12 + 0x84u);
    t = rd32(t + 0x10cu);
    wr32(sp + 0x0cu, rd32(t + 0x124u));
    call_0553fc(0x8c0fc51cu);

    /* 0x8c040614..0x8c04062c */
    fr4 = rdf32(0x8c0406f0u);
    fr3 = rdf32(0x8c0406f4u);
    fr4 = fr4 * fr3;
    wrf32(0x8c0a77f4u, fr4);
    wr32(sp + 0x08u, 4u);

    /* 0x8c040630: block A */
loop_head:
    if ((rd32(r13) & 1u) == 0u) goto a_tail;
    if (r13 == r12) goto a_tail;
    if (rd32(r12 + 0x14cu) == rd32(r13 + 0x84u)) goto a_tail;
    p = rd32(r13 + 0x84u);
    wr32(sp, p);
    s = rd32(p + 0x10cu);
    wr32(sp + 0x04u, s);
    if ((rd32(p + 0x64u) & 2u) != 0u) goto a_tail;
    if (rd32(s + 0x124u) == rd32(sp + 0x0cu)) goto a_tail;
    fr4 = rdf32(0x8c040704u);
    if (call_017c(r12, p, fr4) == 0u) goto a_tail;
    p2 = rd32(p + 0x108u);
    wr32(sp, p2);
    call_063198(sp + 0x60u, 0x8c0fd58cu, p2 + 0x24u);
    call_061f60(sp + 0x50u, sp + 0x60u);
    q = rd32(s + 0x124u);
    wr32(sp, q);
    if (rd32(0x8c0a5acc) != 1u) goto a_else;
    if (q != rd32(0x8c0a5ad4)) goto a_else;
    fr5 = rdf32(sp + 0x58u);
    fr4 = rdf32(sp + 0x54u);
    call_015ea0(208u, fr4, fr5);
    goto a_tail;

a_else:
    ad = 0x8c0a40acu + (q << 2);
    wr32(sp + 0x04u, ad);
    fr3 = rdf32(sp + 0x58u);
    va = rd32(ad);
    wrf32(sp + 0x40u, fr3);
    fr2 = rdf32(0x8c04084cu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x48u, fr3);
    fr6 = fr3;
    fr6 = fr6 + fr2;
    fr3 = rdf32(0x8c040850u);
    fr5 = rdf32(sp + 0x40u);
    fr4 = rdf32(sp + 0x48u);
    fr5 = fr5 + fr3;
    fr4 = fr4 + fr3;
    call_054adc(va, fr4, fr5, fr6, fr7);
    ad = rd32(sp + 0x04u);
    vb = rd32(ad);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x24u, fr3);
    fr2 = rdf32(0x8c04084cu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x28u, fr3);
    fr1 = rdf32(0x8c040850u);
    fr5 = rdf32(sp + 0x24u);
    fr6 = fr3;
    fr6 = fr6 + fr1;
    fr5 = fr5 + fr1;
    fr4 = fr3;
    fr4 = fr4 + fr2;
    call_054adc(vb, fr4, fr5, fr6, fr7);

    /* 0x8c04078a: tail of A, then block B */
a_tail:
    counter = rd32(sp + 0x08u) - 1u;
    r13 = r13 + 0x26cu;
    wr32(sp + 0x08u, counter);
    if ((rd32(r13) & 1u) != 0u) goto b1;
    goto b_tail;

b1:
    if (r13 == r12) goto b_tail;
    if (rd32(r12 + 0x14cu) == rd32(r13 + 0x84u)) goto b_tail;
    p = rd32(r13 + 0x84u);
    wr32(sp, p);
    s = rd32(p + 0x10cu);
    wr32(sp + 0x04u, s);
    if ((rd32(p + 0x64u) & 2u) != 0u) goto b_tail;
    if (rd32(s + 0x124u) == rd32(sp + 0x0cu)) goto b_tail;
    fr4 = rdf32(0x8c040854u);
    if (call_017c(r12, p, fr4) == 0u) goto b_tail;
    p2 = rd32(p + 0x108u);
    wr32(sp, p2);
    call_063198(sp + 0x60u, 0x8c0fd58cu, p2 + 0x24u);
    call_061f60(sp + 0x50u, sp + 0x60u);
    q = rd32(s + 0x124u);
    wr32(sp, q);
    if (rd32(0x8c0a5acc) != 1u) goto b_else;
    if (q != rd32(0x8c0a5ad4)) goto b_else;
    fr5 = rdf32(sp + 0x58u);
    fr4 = rdf32(sp + 0x54u);
    call_015ea0(208u, fr4, fr5);
    goto b_tail;

b_else:
    ad = 0x8c0a40acu + (q << 2);
    wr32(sp + 0x04u, ad);
    fr3 = rdf32(sp + 0x58u);
    va = rd32(ad);
    wrf32(sp + 0x38u, fr3);
    fr2 = rdf32(0x8c04099cu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x3cu, fr3);
    fr6 = fr3;
    fr6 = fr6 + fr2;
    fr3 = rdf32(0x8c0409a0u);
    fr5 = rdf32(sp + 0x38u);
    fr4 = rdf32(sp + 0x3cu);
    fr5 = fr5 + fr3;
    fr4 = fr4 + fr3;
    call_054adc(va, fr4, fr5, fr6, fr7);
    ad = rd32(sp + 0x04u);
    vb = rd32(ad);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x20u, fr3);
    fr2 = rdf32(0x8c04099cu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x34u, fr3);
    fr1 = rdf32(0x8c0409a0u);
    fr5 = rdf32(sp + 0x20u);
    fr6 = fr3;
    fr6 = fr6 + fr1;
    fr5 = fr5 + fr1;
    fr4 = fr3;
    fr4 = fr4 + fr2;
    call_054adc(vb, fr4, fr5, fr6, fr7);

    /* 0x8c0408da: tail of B, then block C */
b_tail:
    counter = rd32(sp + 0x08u) - 1u;
    r13 = r13 + 0x26cu;
    wr32(sp + 0x08u, counter);
    if ((rd32(r13) & 1u) != 0u) goto c1;
    goto c_tail;

c1:
    if (r13 == r12) goto c_tail;
    if (rd32(r12 + 0x14cu) == rd32(r13 + 0x84u)) goto c_tail;
    p = rd32(r13 + 0x84u);
    wr32(sp, p);
    s = rd32(p + 0x10cu);
    wr32(sp + 0x04u, s);
    if ((rd32(p + 0x64u) & 2u) != 0u) goto c_tail;
    if (rd32(s + 0x124u) == rd32(sp + 0x0cu)) goto c_tail;
    fr4 = rdf32(0x8c0409a4u);
    if (call_017c(r12, p, fr4) == 0u) goto c_tail;
    p2 = rd32(p + 0x108u);
    wr32(sp, p2);
    call_063198(sp + 0x60u, 0x8c0fd58cu, p2 + 0x24u);
    call_061f60(sp + 0x50u, sp + 0x60u);
    q = rd32(s + 0x124u);
    wr32(sp, q);
    if (rd32(0x8c0a5acc) != 1u) goto c_else;
    if (q != rd32(0x8c0a5ad4)) goto c_else;
    fr5 = rdf32(sp + 0x58u);
    fr4 = rdf32(sp + 0x54u);
    call_015ea0(208u, fr4, fr5);
    goto c_tail;

c_else:
    ad = 0x8c0a40acu + (q << 2);
    wr32(sp + 0x04u, ad);
    fr3 = rdf32(sp + 0x58u);
    va = rd32(ad);
    wrf32(sp + 0x44u, fr3);
    fr2 = rdf32(0x8c040afcu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x4cu, fr3);
    fr6 = fr3;
    fr6 = fr6 + fr2;
    fr3 = rdf32(0x8c040b00u);
    fr5 = rdf32(sp + 0x44u);
    fr4 = rdf32(sp + 0x4cu);
    fr5 = fr5 + fr3;
    fr4 = fr4 + fr3;
    call_054adc(va, fr4, fr5, fr6, fr7);
    ad = rd32(sp + 0x04u);
    vb = rd32(ad);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x18u, fr3);
    fr2 = rdf32(0x8c040afcu);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x1cu, fr3);
    fr1 = rdf32(0x8c040b00u);
    fr5 = rdf32(sp + 0x18u);
    fr6 = fr3;
    fr6 = fr6 + fr1;
    fr5 = fr5 + fr1;
    fr4 = fr3;
    fr4 = fr4 + fr2;
    call_054adc(vb, fr4, fr5, fr6, fr7);

    /* 0x8c040a2a: tail of C, then block D */
c_tail:
    counter = rd32(sp + 0x08u) - 1u;
    r13 = r13 + 0x26cu;
    wr32(sp + 0x08u, counter);
    if ((rd32(r13) & 1u) != 0u) goto d1;
    goto d_tail;

d1:
    if (r13 == r12) goto d_tail;
    if (rd32(r12 + 0x14cu) == rd32(r13 + 0x84u)) goto d_tail;
    p = rd32(r13 + 0x84u);
    wr32(sp, p);
    s = rd32(p + 0x10cu);
    wr32(sp + 0x04u, s);
    if ((rd32(p + 0x64u) & 2u) != 0u) goto d_tail;
    if (rd32(s + 0x124u) == rd32(sp + 0x0cu)) goto d_tail;
    fr4 = rdf32(0x8c040b04u);
    if (call_017c(r12, p, fr4) == 0u) goto d_tail;
    p2 = rd32(p + 0x108u);
    wr32(sp, p2);
    call_063198(sp + 0x60u, 0x8c0fd58cu, p2 + 0x24u);
    call_061f60(sp + 0x50u, sp + 0x60u);
    q = rd32(s + 0x124u);
    wr32(sp, q);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x10u, fr3);
    fr3 = rdf32(sp + 0x54u);
    wrf32(sp + 0x14u, fr3);
    if (rd32(0x8c0a5acc) != 1u) goto d_else;
    if (q != rd32(0x8c0a5ad4)) goto d_else;
    fr5 = rdf32(sp + 0x10u);
    fr4 = rdf32(sp + 0x14u);
    call_015ea0(208u, fr4, fr5);
    goto d_tail;

d_else:
    ad = 0x8c0a40acu + (q << 2);
    wr32(sp + 0x04u, ad);
    fr3 = rdf32(0x8c040bb4u);
    fr7 = rdf32(sp + 0x10u);
    fr6 = rdf32(sp + 0x14u);
    fr7 = fr7 + fr3;
    va = rd32(ad);
    fr6 = fr6 + fr3;
    fr3 = rdf32(0x8c040bb8u);
    fr5 = rdf32(sp + 0x10u);
    fr4 = rdf32(sp + 0x14u);
    fr5 = fr5 + fr3;
    fr4 = fr4 + fr3;
    call_054adc(va, fr4, fr5, fr6, fr7);
    ad = rd32(sp + 0x04u);
    vb = rd32(ad);
    fr3 = rdf32(sp + 0x58u);
    wrf32(sp + 0x2cu, fr3);
    fr2 = rdf32(0x8c040bb4u);
    fr7 = fr3;
    fr3 = rdf32(sp + 0x54u);
    fr7 = fr7 + fr2;
    wrf32(sp + 0x30u, fr3);
    fr1 = rdf32(0x8c040bb8u);
    fr5 = rdf32(sp + 0x2cu);
    fr6 = fr3;
    fr6 = fr6 + fr1;
    fr5 = fr5 + fr1;
    fr4 = fr3;
    fr4 = fr4 + fr2;
    call_054adc(vb, fr4, fr5, fr6, fr7);

    /* 0x8c040b7e: loop tail; the loop itself only repeats while the counter is positive */
d_tail:
    counter = rd32(sp + 0x08u) - 1u;
    wr32(sp + 0x08u, counter);
    r13 = r13 + 0x26cu;
    if ((s32)counter > 0) goto loop_head;

    /* 0x8c040b90 */
    fr3 = rdf32(0x8c040bbcu);
    fr4 = 1.0f;
    fr4 = fr4 * fr3;
    wrf32(0x8c0a77f4u, fr4);
}
