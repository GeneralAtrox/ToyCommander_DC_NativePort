#include "tc_rt.h"

u32 fn_8c046dbc(s32 param_r4, f32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4)
{
    TcArgs args = {{0}, {0}};
    /* Guest stack frame base: the original's r15 after its prologue (sp + 0x78 .. sp + 0x88 hold the saved registers). */
    u32 sp = 0x8cffdf78u;
    u32 a = (u32)param_r4;
    u32 out = param_r7;
    u32 p;
    u32 q;
    u32 v;
    u32 t;
    u32 i;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    f32 fe;
    f32 ff;
    f32 fg;

    wr32(sp + 0x04, a);
    wrf32(sp + 0x0c, param_r5);
    wr32(sp + 0x00, param_r6);
    wrf32(sp + 0x08, param_fr4);

    /* refcount increment at *(*(G) + 0xcc) */
    p = rd32(0x8c0c78a0u);
    q = rd32(p + 0xcc);
    wr32(q, rd32(q) + 1);

    v = rd32(a + 0x108);
    wr32(sp + 0x10, v);

    args.r[0] = sp + 0x14;
    args.r[1] = v;
    args.r[2] = rd32(sp + 0x0c);
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    /* r15 is still the frame base here: s[i] = @(4*i,r15) */
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c0113b8u, &args);

    if (param_r6 != 0) {
        wr32(param_r6, rd32(sp + 0x38));
        wr32(param_r6 + 4, rd32(sp + 0x3c));
        wr32(param_r6 + 8, rd32(sp + 0x40));
    }

    wr32(sp + 0x44, a);
    wr32(sp + 0x48, rd32(sp + 0x38));
    wr32(sp + 0x4c, rd32(sp + 0x3c));
    wr32(sp + 0x50, rd32(sp + 0x40));
    wrf32(sp + 0x60, rdf32(sp + 0x08));
    wrf32(sp + 0x64, rdf32(sp + 0x08));
    wr32(sp + 0x74, 0);

    f5 = rdf32(sp + 0x34);
    f4 = rdf32(sp + 0x28);
    f6 = rdf32(sp + 0x1c);
    wrf32(sp + 0x5c, f5);
    wrf32(sp + 0x58, f4);
    wrf32(sp + 0x54, f6);

    /* second refcount increment, through G again */
    p = rd32(0x8c0c78a0u);
    q = rd32(p + 0xcc);
    wr32(q, rd32(q) + 1);
    q = rd32(rd32(0x8c0c78a0u) + 0xcc);

    /* stack arguments of the second call */
    wr32(sp - 4, sp + 0x44);
    wr32(sp - 8, 0x8c046b2au);
    wr32(sp - 12, rd32(q + 0x44));
    wr32(sp - 24, rd32(sp + 0x54));
    wr32(sp - 20, rd32(sp + 0x58));
    wr32(sp - 16, rd32(sp + 0x5c));
    wr32(sp - 36, rd32(sp + 0x48));
    wr32(sp - 32, rd32(sp + 0x4c));
    wr32(sp - 28, rd32(sp + 0x50));

    args.r[0] = q + 0xc;
    args.r[1] = q + 0x30;
    args.r[2] = rd32(q + 0x3c);
    args.r[3] = rd32(q + 0x40);
    args.fr[0] = rdf32(sp + 0x60);
    args.fr[1] = f5;
    args.fr[2] = f6;
    /* r15 is sp - 36 at this jsr (three pushes and two sub): s[i] = @(4*i,r15) */
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp - 36u + 4u * i);
    }
    (void)tc_call(0x8c060808u, &args);

    t = rd32(sp + 0x74);
    if (t != 0) {
        wr32(out, rd32(sp + 0x68));
        wr32(out + 4, rd32(sp + 0x6c));
        wr32(out + 8, rd32(sp + 0x70));
        return 1;
    }

    wr32(out, rd32(sp + 0x38));
    wr32(out + 4, rd32(sp + 0x3c));
    wr32(out + 8, rd32(sp + 0x40));

    fa = rdf32(out);
    fb = rdf32(sp + 0x54);
    fc = rdf32(out + 4);
    fd = rdf32(sp + 0x58);
    fe = rdf32(sp + 0x60);
    ff = rdf32(sp + 0x5c);
    fg = rdf32(out + 8);

    fc = fc + fe * fd;
    fg = fg + fe * ff;
    fa = fa + fe * fb;

    wrf32(out + 8, fg);
    wrf32(out + 4, fc);
    wrf32(out, fa);
    return 0;
}
