#include "tc_rt.h"

static void fill_stack_args(TcArgs *a, u32 fp)
{
    u32 k;
    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(fp + 4 * k);
    }
}

void fn_8c05c3a2(u32 param_r4, u32 param_r5)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };
    u32 fp = 0x8cffe000u - 0x12cu;
    u32 r13 = param_r4;
    u32 x34;
    u32 x3c;
    u32 k;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wr32(fp + 0x0c, param_r5);
    x34 = rd32(r13 + 0x34);
    if (x34 == 0) {
        return;
    }

    x3c = rd32(r13 + 0x3c);
    wr32(fp + 0x00, x3c);
    if (x3c != 0) {
        a.r[0] = r13;
        a.r[1] = x3c;
        a.r[2] = rd32(fp + 0x0c);
        fill_stack_args(&a, fp);
        (void)tc_call(0x8c05c2f8u, &a);
        return;
    }

    for (k = 0; k < 0x24; k += 4) {
        wr32(fp + 0x38 + k, rd32(r13 + k));
    }

    if ((rd8(r13 + 0x30) & 1u) != 0) {
        a.r[0] = fp + 0x5c;
        a.r[1] = r13;
        a.r[2] = rd32(r13 + 0x34) + 0x0c;
        fill_stack_args(&a, fp);
        (void)tc_call(0x8c062d38u, &a);
        fr6 = rdf32(fp + 0x5c);
        fr5 = rdf32(fp + 0x60);
        fr7 = rdf32(fp + 0x64);
        fr6 = -fr6;
        fr5 = -fr5;
        fr4 = -fr7;
        wrf32(fp + 0x64, fr4);
        wrf32(fp + 0x60, fr5);
        wrf32(fp + 0x5c, fr6);
    } else {
        wrf32(fp + 0x5c, 0.0f);
        wrf32(fp + 0x64, 0.0f);
        wrf32(fp + 0x60, 0.0f);
    }

    a.r[0] = fp + 0x38;
    fill_stack_args(&a, fp);
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sh4_fsrra(fr0);
    wrf32(fp + 0x04, fr0);
    fr4 = fr0;

    a.r[0] = fp + 0x14;
    a.r[1] = fp + 0x38;
    a.fr[0] = fr4;
    fill_stack_args(&a, fp);
    (void)tc_call(0x8c06263au, &a);

    fr4 = 1.0f;
    wr32(fp + 0x10, fp + 0x68);
    wr32(fp + 0x00, fp + 0x68);
    x34 = rd32(r13 + 0x34);
    wr32(fp + 0x08, rd32(x34 + 0x4) + x34);
    fr3 = rdf32(fp + 0x04);
    fr4 = fr4 / fr3;

    a.r[0] = fp;
    a.r[1] = fp + 0x08;
    a.r[2] = fp + 0x38;
    a.r[3] = fp + 0x14;
    a.fr[0] = fr4;
    fill_stack_args(&a, fp);
    (void)tc_call(0x8c05b466u, &a);

    x34 = rd32(fp + 0x10);
    wr32(fp + 0x00, x34);
    a.r[0] = r13;
    a.r[1] = x34;
    a.r[2] = rd32(fp + 0x0c);
    fill_stack_args(&a, fp);
    (void)tc_call(0x8c05c2f8u, &a);
}
