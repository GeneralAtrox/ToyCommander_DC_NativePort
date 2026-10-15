#include "tc_rt.h"

/* jsr 0x8c06263a with r4 = r5 = self and fr4 = quot (asm 0x8c0356fa, 0x8c035712, 0x8c03572a). */
static void call_263a(u32 target, u32 self, f32 quot)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    args.r[0] = self;
    args.r[1] = self;
    args.fr[0] = quot;
    (void)tc_call(target, &args);
}

void fn_8c03561c(s32 param_2)
{
    u32 base = (u32)param_2;
    u32 off;
    u32 ptr;
    u32 b;
    u32 q;
    u32 q4;
    u32 target;
    u8 mode;
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 st0;
    f32 st4 = 0.0f;
    f32 st8 = 0.0f;
    f32 st12 = 0.0f;

    /* 0x8c03562a..0x8c035630: st0 = *(f32 *)(base + 0xd8) * K1 */
    off = (u32)(s32)(s16)rd16(0x8c035674);
    fr3 = rdf32(0x8c03567c);
    fr2 = rdf32(base + off);
    fr2 = fr2 * fr3;
    st0 = fr2;

    /* 0x8c035634..0x8c03563c: q = *(u32 *)(base+0x34) + *(u32 *)(...+4), mode = *(u8 *)q */
    ptr = rd32(base + 0x34);
    b = rd32(ptr + 4);
    q = ptr + b;
    mode = rd8(q);

    if (mode == 0) {
        /* 0x8c03564a */
        q4 = q + 4;
        fr4 = rdf32(q4 + 0x40);
        fr2 = fr4;
        fr2 = fr2 * fr4;
        st8 = fr2;
        fr4 = rdf32(q4 + 0x44);
        fr2 = fr4;
        fr2 = fr2 * fr4;
        st4 = fr2;
        fr4 = rdf32(q4 + 0x48);
        fr2 = fr4;
        fr2 = fr2 * fr4;
        st12 = fr2;
    } else if (mode == 1) {
        /* 0x8c035680 */
        fr4 = rdf32(q + 4 + 0xc);
        fr2 = fr4;
        fr2 = fr2 * fr4;
        st12 = fr2;
        st4 = fr2;
        st8 = fr2;
    }

    /* 0x8c035696: jsr 0x8c0622f6 with r4 = base + 0x54, fr4 = 0.0 */
    target = rd32(0x8c035784);
    args.r[0] = base + 0x54;
    args.fr[0] = 0.0f;
    (void)tc_call(target, &args);

    /* 0x8c0356a0..0x8c0356bc: *(f32 *)(base+0x54) = K2 / ((st4 + st12) * st0) */
    fr1 = st0;
    fr4 = rdf32(0x8c035788);
    fr3 = st12;
    fr2 = st4;
    fr0 = fr4;
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr1;
    fr0 = fr0 / fr2;
    wrf32(base + 0x54, fr0);

    /* 0x8c0356be..0x8c0356d0: *(f32 *)(base+0x64) = K2 / ((st8 + st12) * st0) */
    fr3 = st12;
    fr2 = st8;
    fr1 = st0;
    fr2 = fr2 + fr3;
    fr0 = fr4;
    fr2 = fr2 * fr1;
    fr0 = fr0 / fr2;
    wrf32(base + 0x64, fr0);

    /* 0x8c0356d2..0x8c0356e6: *(f32 *)(base+0x74) = K2 / ((st8 + st4) * st0) */
    fr3 = st4;
    fr2 = st8;
    fr1 = st0;
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr1;
    fr4 = fr4 / fr2;
    wrf32(base + 0x74, fr4);

    /* 0x8c0356e8..0x8c0356fa: if (*(f32 *)(base+0x54) > K3) call 0x8c06263a */
    target = rd32(0x8c03578c);
    fr3 = rdf32(0x8c035790);
    fr2 = rdf32(base + 0x54);
    if (fr2 > fr3) {
        fr2 = rdf32(base + 0x54);
        fr4 = fr3 / fr2;
        call_263a(target, base + 0x54, fr4);
    }

    /* 0x8c035716..0x8c035728: if (*(f32 *)(base+0x64) > K3) call 0x8c06263a */
    fr3 = rdf32(0x8c035790);
    fr2 = rdf32(base + 0x64);
    if (fr2 > fr3) {
        fr2 = rdf32(base + 0x64);
        fr4 = fr3 / fr2;
        call_263a(target, base + 0x54, fr4);
    }

    /* 0x8c03572e..0x8c03573a: if (*(f32 *)(base+0x74) > K3) call 0x8c06263a */
    fr3 = rdf32(0x8c035790);
    fr2 = rdf32(base + 0x74);
    if (fr2 > fr3) {
        fr2 = rdf32(base + 0x74);
        fr4 = fr3 / fr2;
        call_263a(target, base + 0x54, fr4);
    }

    /* 0x8c03572e: *(u32 *)(base + 0x10c) = 0 */
    wr32(base + (u32)(s32)(s16)rd16(0x8c03577a), 0);
}
