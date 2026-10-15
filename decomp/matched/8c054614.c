#include "tc_rt.h"

void fn_8c054614(void)
{
    TcArgs args = {0};
    u32 r11;
    u32 r13;
    u32 flags;
    f32 fd;
    f32 fc;
    f32 t;
    f32 s0;
    f32 s1;
    f32 s2;
    f32 e0;
    f32 e1;
    f32 e2;
    f32 z0;
    f32 z1;
    f32 z2;
    f32 k0;
    f32 k1;
    f32 k2;

    r11 = rd32(0x8c0fc3d4u);

check:
    if (r11 == 0) {
        return;
    }
    flags = rd32(r11 + 0x74);
    if ((flags & 1) == 0) {
        goto next;
    }
    if (rd32(r11 + 0xf0) == 0) {
        goto next;
    }
    r13 = rd32(0x8c0a76c4u) - rd32(r11 + 0xec);
    if ((rd32(r11 + 0x74) & 4) != 0) {
        goto l700;
    }
    if ((s32)r13 <= (s32)rd32(r11 + 0xb8)) {
        wr32(r11 + 0x34, rd32(r11 + 0x88));
        wr32(r11 + 0x38, rd32(r11 + 0x8c));
        wr32(r11 + 0x3c, rd32(r11 + 0x90));
        goto next;
    }
    r13 -= rd32(r11 + 0xb8);
    if ((s32)r13 > (s32)rd32(r11 + 0xc4)) {
        goto l6fc;
    }
    fd = (f32)(s32)r13;
    fc = (f32)(s32)rd32(r11 + 0xc4);
    if (fc > 0.0f) {
        t = fd / fc;
        s0 = rdf32(r11 + 0x88);
        s1 = rdf32(r11 + 0x8c);
        s2 = rdf32(r11 + 0x90);
        e0 = rdf32(r11 + 0xa4);
        e1 = rdf32(r11 + 0xa8);
        e2 = rdf32(r11 + 0xac);
        k0 = e0 - s0;
        k1 = e1 - s1;
        k2 = e2 - s2;
        wrf32(r11 + 0x3c, s2 + t * k2);
        wrf32(r11 + 0x38, s1 + t * k1);
        wrf32(r11 + 0x34, s0 + t * k0);
    } else {
        wr32(r11 + 0x34, rd32(r11 + 0x88));
        wr32(r11 + 0x38, rd32(r11 + 0x8c));
        wr32(r11 + 0x3c, rd32(r11 + 0x90));
    }
    goto next;

l6fc:
    r13 -= rd32(r11 + 0xc4);

l700:
    if ((s32)r13 > (s32)rd32(r11 + 0xd0)) {
        goto l71a;
    }
    wr32(r11 + 0x34, rd32(r11 + 0xa4));
    wr32(r11 + 0x38, rd32(r11 + 0xa8));
    wr32(r11 + 0x3c, rd32(r11 + 0xac));
    goto next;

l71a:
    r13 -= rd32(r11 + 0xd0);
    if ((rd32(r11 + 0x74) & 2) == 0) {
        goto l74e;
    }
    if (rd32(r11 + 0xf0) != 0xffffffffu) {
        wr32(r11 + 0xf0, rd32(r11 + 0xf0) - 1);
    }
    if (rd32(r11 + 0xf0) == 0) {
        goto next;
    }
    args.r[0] = r11;
    (void)tc_call(0x8c05438au, &args);
    r13 += rd32(0x8c0a76c4u);
    wr32(r11 + 0xec, r13);
    goto next;

l74e:
    if ((s32)r13 > (s32)rd32(r11 + 0xdc)) {
        goto l7c6;
    }
    fd = (f32)(s32)r13;
    fc = (f32)(s32)rd32(r11 + 0xdc);
    if (fc > 0.0f) {
        t = fd / fc;
        e0 = rdf32(r11 + 0xa4);
        e1 = rdf32(r11 + 0xa8);
        e2 = rdf32(r11 + 0xac);
        z0 = rdf32(r11 + 0xf4);
        z1 = rdf32(r11 + 0xf8);
        z2 = rdf32(r11 + 0xfc);
        k0 = z0 - e0;
        k1 = z1 - e1;
        k2 = z2 - e2;
        wrf32(r11 + 0x3c, e2 + t * k2);
        wrf32(r11 + 0x38, e1 + t * k1);
        wrf32(r11 + 0x34, e0 + t * k0);
    } else {
        wr32(r11 + 0x34, rd32(r11 + 0xa4));
        wr32(r11 + 0x38, rd32(r11 + 0xa8));
        wr32(r11 + 0x3c, rd32(r11 + 0xac));
    }
    goto next;

l7c6:
    r13 -= rd32(r11 + 0xdc);
    wr32(r11 + 0x34, rd32(r11 + 0xf4));
    wr32(r11 + 0x38, rd32(r11 + 0xf8));
    wr32(r11 + 0x3c, rd32(r11 + 0xfc));
    if ((rd32(r11 + 0x74) & 4) == 0) {
        goto l7ee;
    }
    if ((s32)r13 <= (s32)rd32(r11 + 0xb8)) {
        goto next;
    }
    r13 -= rd32(r11 + 0xb8);

l7ee:
    if (rd32(r11 + 0xf0) != 0xffffffffu) {
        wr32(r11 + 0xf0, rd32(r11 + 0xf0) - 1);
    }
    if (rd32(r11 + 0xf0) == 0) {
        goto next;
    }
    args.r[0] = r11;
    (void)tc_call(0x8c05438au, &args);
    r13 += rd32(0x8c0a76c4u);
    wr32(r11 + 0xec, r13);
    goto next;

next:
    r11 = rd32(r11 + 0x70);
    goto check;
}
