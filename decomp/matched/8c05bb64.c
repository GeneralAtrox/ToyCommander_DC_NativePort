#include "tc_rt.h"

/* Callee stack-argument words: s[i] = @(4*i,r15) at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

s32 fn_8c05bb64(u32 param_4, s32 param_5, u32 param_6)
{
    u32 sp;
    u32 r2, r4, r5, r6, r7, r12;
    f32 fr4, fr5, fr6, fr7, fr8, fr9;

    /* 8c05bb64..8c05bb78: push r13, r12, PR (12 bytes), frame of 164 bytes, call fn_8c061498 (fr0 unused) */
    sp = 0x8cffe000u - 12u - 164u;
    wr32(sp, param_4);
    r12 = (u32)param_5;
    r6 = param_6;
    r7 = 0u;
    wr32(sp + 4u, param_6);
    r4 = 0x8c0fd58cu;
    r5 = (u32)param_5;
    r12 = r12 + 4u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_callf(0x8c061498u, &a);
    }

    /* 8c05bb7c..8c05bb9a: fn_8c061bc8 x3 on the frame at sp+128, sp+140, sp+152 */
    r4 = sp + 0x80u;
    r5 = r12 + 0x1cu;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c061bc8u, &a);
    }
    r4 = sp + 0x8cu;
    r5 = r12 + 0x28u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c061bc8u, &a);
    }
    r4 = sp + 0x98u;
    r5 = r12 + 0x34u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c061bc8u, &a);
    }

    /* 8c05bb9c..8c05bbaa: fn_8c062696(sp+128, sp+128, r12+0x40) */
    r4 = sp + 0x80u;
    r5 = sp + 0x80u;
    r6 = r12 + 0x40u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c062696u, &a);
    }

    /* 8c05bbac..8c05bbde: float pre-pass on the frame, then fn_8c061bbc(sp+0x14, sp+8) */
    r4 = rd32(sp);
    r6 = r12 + 0x10u;
    r7 = sp;
    r4 = r4 + 0x24u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 8u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr4 = rdf32(r6);
    fr9 = fr9 + fr7;
    fr5 = rdf32(r4);
    fr8 = fr8 + fr6;
    r4 = sp;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    r5 = sp;
    wrf32(r7, fr9);
    r5 = sp + 8u;
    r4 = sp + 0x14u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c061bbcu, &a);
    }

    /* 8c05bbe0..8c05bc66: float butterfly on the frame, then fn_8c06263a(sp+128, sp+128, 2.0f) */
    r6 = sp + 0x80u;
    r4 = sp + 0x14u;
    r7 = sp;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r7 = sp + 0x14u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r7;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r5 + 8u;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    r4 = sp + 0x14u;
    fr5 = fr5 - fr4;
    r6 = sp + 0x8cu;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r7 = sp;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = sp + 0x14u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr5 = rdf32(r4);
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = fr8 - fr7;
    r4 = sp + 0x14u;
    fr4 = rdf32(r6);
    fr9 = fr9 - fr6;
    r6 = sp + 0x98u;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = sp;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = sp + 0x14u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    fr5 = fr5 - fr4;
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r4 = sp + 0x80u;
    r5 = sp + 0x80u;
    {
        TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7, fr8, fr9, 0.0f, 0.0f}, {0}};
        set_stack_args(&a, sp);
        tc_callf(0x8c06263au, &a);
    }

    /* 8c05bc68..8c05bd36: pair-wise float sums/differences into the frame, then bra to 8c05bd38 */
    r6 = sp + 0x80u;
    r2 = sp + 0x20u;
    r7 = r2 + 0xcu;
    wr32(sp, r2);
    r5 = r7 + 8u;
    wr32(r2, rd32(sp + 0x14u));
    wr32(r2 + 4u, rd32(sp + 0x18u));
    wr32(r2 + 8u, rd32(sp + 0x1cu));
    r4 = rd32(sp);
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr8 = fr8 + fr6;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 + fr7;
    r6 = 0x8cu;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r4 = r2;
    r4 = r4 + 0xcu;
    r6 = r6 + sp;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r7 = r2;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x18u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = fr8 + fr7;
    fr5 = rdf32(r4);
    r4 = r2;
    fr4 = rdf32(r6);
    fr9 = fr9 + fr6;
    r5 = r7;
    r6 = 0x80u;
    fr5 = fr5 + fr4;
    r4 = r4 + 0x18u;
    r5 = r5 + 8u;
    r6 = r6 + sp;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = r2;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x24u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr6;
    r6 = 0x98u;
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    r4 = r2;
    r6 = r6 + sp;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = r2;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r7 = r7 + 0x30u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r5 + 8u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr9 = fr9 + fr7;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);

    /* 8c05bd38..8c05bdba: tail of the float pass, then fn_8c05baac(r2, param_6) */
    fr5 = fr5 + fr4;
    r6 = 0x80u;
    fr8 = fr8 + fr6;
    r4 = r2;
    r6 = r6 + sp;
    r4 = r4 + 0x30u;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r7 = r2;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x3cu;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = fr9 + fr7;
    fr5 = rdf32(r4);
    r4 = r2;
    fr4 = rdf32(r6);
    fr8 = fr8 + fr6;
    r6 = 0x8cu;
    r4 = r4 + 0x3cu;
    fr5 = fr5 + fr4;
    r6 = r6 + sp;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r7 = r2;
    r7 = r7 + 0x48u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r5 + 8u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr8 = fr8 + fr6;
    fr4 = rdf32(r6);
    r6 = 0x80u;
    fr5 = rdf32(r4);
    r4 = r2;
    fr9 = fr9 + fr7;
    r4 = r4 + 0x48u;
    r6 = r6 + sp;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = r2;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x54u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr9 = fr9 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r5 = rd32(sp + 4u);
    r4 = r2;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}};
        set_stack_args(&a, sp);
        tc_call(0x8c05baacu, &a);
    }

    /* 8c05bdc0..8c05bdd0: return r12+0x4c (r12 = param_5+4); frame popped */
    return (s32)(r12 + 0x4cu);
}
