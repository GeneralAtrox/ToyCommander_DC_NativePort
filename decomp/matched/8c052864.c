#include "tc_rt.h"

/* Calls a guest function: r4..r7, fr4/fr5, and the words at sp..sp+28 as its stack arguments. */
static u32 call_fn(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    for (i = 2; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &a);
}

void fn_8c052864(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    /* r15 after the prologue: entry r15 0x8cffe000 less the 0x1c saves and 0x68 locals */
    const u32 fp = 0x8cffe000u - 0x84u;
    const u32 blk = fp + 0x58u; /* r13 */
    u32 sp = fp;                /* r15, moves with the stack pushes before each call */
    u32 p;
    u32 g;
    u32 res;
    u32 r6;
    u32 r12;
    u32 ptr;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    wr32(fp + 0x3c, param_r4);
    wrf32(fp + 0x8, param_fr4);
    wrf32(fp + 0x4, param_fr5);
    g = rd32(0x8c0fc384u);
    wr32(fp, g);
    res = call_fn(0x8c0525ba, sp, g, param_r4, 0, 0, param_fr4, param_fr5);
    if (res == 0 || rd32(res) == 0) {
        return;
    }

    p = param_r5;
    fr6 = rdf32(res + 0x1c);
    fr5 = rdf32(p);
    fr4 = rdf32(p + 0x4);
    fr5 = fr5 * fr6;
    fr4 = fr4 * fr6;
    wrf32(fp + 0x60, fr5);
    wrf32(fp + 0x64, fr4);
    fr3 = rdf32(p + 0x4);
    fr2 = rdf32(res + 0x20);
    fr2 = fr2 * fr3;
    fr2 = -fr2;
    wrf32(blk, fr2);
    fr2 = rdf32(res + 0x20);
    fr3 = rdf32(p);
    fr2 = fr2 * fr3;
    wrf32(blk + 0x4, fr2);

    if (rd32(res) != rd32(0x8c0a76f4u) || rd32(0x8c0fc388u) == 0) {
        wr8(0x8c0fc5c5u, (u8)((rd8(0x8c0fc5c5u) & 0x9f) | 0x20));
        r12 = rd32(res);
        if (r12 != 0) {
            wr32(0x8c0fc5bcu + 0xc, r12);
            call_fn(0x8c0553fc, sp, 0x8c0fc5bcu, 0, 0, 0, fr4, fr5);
        }
        wr8(0x8c0fc5c5u, (u8)(rd8(0x8c0fc5c5u) & 0x9f));
        wr32(0x8c0a76f4u, rd32(res));
    }

    /* first 0x8c0583a6 call */
    fr5 = rdf32(res + 0x8);
    fr4 = rdf32(res + 0x4);
    fr3 = rdf32(0x8c0a77a4u);
    ptr = sp + 0x48;
    r6 = rd32(rd32(sp) + 0xc);
    wrf32(sp + 0x18, fr3);
    fr3 = rdf32(sp + 0x4);
    wrf32(sp + 0x1c, fr3);
    fr3 = rdf32(sp + 0x8);
    wrf32(sp + 0x2c, fr3);
    fr3 = 0.0f;
    wrf32(ptr, fr3);
    fr2 = rdf32(sp + 0x2c);
    wrf32(ptr + 0x4, fr2);
    fr3 = rdf32(sp + 0x1c);
    wrf32(ptr + 0x8, fr3);
    fr3 = rdf32(sp + 0x18);
    wrf32(ptr + 0xc, fr3);
    wrf32(sp + 0x40, fr4);
    wrf32(sp + 0x44, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_fn(0x8c0583a6, sp, sp + 0x4c, sp + 0x44, r6, 0xff000000u, fr4, fr5);

    /* second 0x8c0583a6 call */
    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(res + 0x8);
    fr4 = rdf32(res + 0xc);
    r6 = rd32(rd32(sp + 0x4) + 0xc);
    ptr = sp + 0x4c;
    wrf32(sp + 0x10, fr3);
    fr3 = rdf32(sp + 0x68);
    fr2 = rdf32(sp + 0x8);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x14, fr2);
    fr3 = rdf32(sp + 0x64);
    fr1 = rdf32(sp + 0xc);
    fr1 = fr1 + fr3;
    fr3 = 0.0f;
    wrf32(sp + 0x18, fr1);
    wrf32(sp + 0x14, fr2);
    wrf32(sp + 0x18, fr1);
    wrf32(ptr, fr3);
    fr2 = rdf32(sp + 0x18);
    wrf32(ptr + 0x4, fr2);
    fr3 = rdf32(sp + 0x14);
    wrf32(ptr + 0x8, fr3);
    fr3 = rdf32(sp + 0x10);
    wrf32(ptr + 0xc, fr3);
    wrf32(sp + 0x44, fr4);
    wrf32(sp + 0x48, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_fn(0x8c0583a6, sp, sp + 0x50, sp + 0x48, r6, 0xff000000u, fr4, fr5);

    /* third 0x8c0583a6 call */
    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(res + 0x10);
    fr4 = rdf32(res + 0x4);
    r6 = rd32(rd32(sp + 0x8) + 0xc);
    ptr = sp + 0x50;
    wrf32(sp + 0x30, fr3);
    fr3 = rdf32(blk + 0x4);
    fr2 = rdf32(sp + 0xc);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x2c, fr2);
    fr3 = rdf32(blk);
    fr2 = rdf32(sp + 0x10);
    fr2 = fr2 + fr3;
    fr3 = 0.0f;
    wrf32(sp + 0x28, fr2);
    wrf32(ptr, fr3);
    fr2 = rdf32(sp + 0x28);
    wrf32(ptr + 0x4, fr2);
    fr3 = rdf32(sp + 0x2c);
    wrf32(ptr + 0x8, fr3);
    fr3 = rdf32(sp + 0x30);
    wrf32(ptr + 0xc, fr3);
    wrf32(sp + 0x48, fr4);
    wrf32(sp + 0x4c, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_fn(0x8c0583a6, sp, sp + 0x54, sp + 0x4c, r6, 0xff000000u, fr4, fr5);

    /* fourth 0x8c0583a6 call */
    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(res + 0x10);
    fr4 = rdf32(res + 0xc);
    r6 = rd32(rd32(sp + 0xc) + 0xc);
    ptr = sp + 0x54;
    wrf32(sp + 0x3c, fr3);
    fr3 = rdf32(sp + 0x70);
    fr2 = rdf32(sp + 0x10);
    fr2 = fr2 + fr3;
    fr3 = rdf32(blk + 0x4);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x40, fr2);
    fr3 = rdf32(sp + 0x6c);
    fr1 = rdf32(sp + 0x14);
    fr1 = fr1 + fr3;
    fr3 = rdf32(blk);
    fr1 = fr1 + fr3;
    fr3 = 0.0f;
    wrf32(sp + 0x44, fr1);
    wrf32(ptr, fr3);
    fr2 = rdf32(sp + 0x44);
    wrf32(ptr + 0x4, fr2);
    fr3 = rdf32(sp + 0x40);
    wrf32(ptr + 0x8, fr3);
    fr3 = rdf32(sp + 0x3c);
    wrf32(ptr + 0xc, fr3);
    wrf32(sp + 0x4c, fr4);
    wrf32(sp + 0x50, fr5);
    sp -= 4;
    wr32(sp, 0xf0000000u);
    call_fn(0x8c0583a6, sp, sp + 0x58, sp + 0x50, r6, 0xff000000u, fr4, fr5);
    sp += 0x10;
}
