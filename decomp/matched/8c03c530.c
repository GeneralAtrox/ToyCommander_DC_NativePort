#include "tc_rt.h"

void fn_8c03c530(s32 param_r4, u32 param_r5)
{
    /* sp = r15 after the prologue. Guest stack address is an assumption. */
    u32 sp = 0x8cffdf90u;
    u32 p = (u32)param_r4;
    u32 q = param_r5;
    u32 r8;
    u32 r9;
    u32 r13;
    u32 flag;
    u32 go;
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 f0 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    f32 f6 = 0.0f;
    f32 f7 = 0.0f;
    f32 f8 = 0.0f;
    f32 f9 = 0.0f;
    f32 f10 = 0.0f;
    /* literal-pool floats: values are not in the annotations (placeholders) */
    f32 c_a = 1.0e-6f;   /* 0x8c03c6e4 */
    f32 c_b = -0.01f;    /* 0x8c03c83c */
    f32 c_c = -8.25f;    /* 0x8c03c840 */
    f32 c_d = -5.5f;     /* 0x8c03c844 */
    f32 c_e = 1.0f;      /* 0x8c03c84c (still unknown) */

    wr32(sp + 4, q);
    r13 = rd32(p + 0x10c);
    r9 = rd32(p + 0x108);
    wr32(sp, r13 + 0xd8);
    r8 = r9 + 0x54;

    a.r[0] = sp + 0x24;
    a.r[1] = r9;
    (void)tc_call(0x8c062e1e, &a);

    f3 = c_a;
    f2 = rdf32(r8 + 0x84);
    f2 = f2 * f3;
    wrf32(sp + 8, f2);

    if (q >= 4) {
        a.r[0] = r8 + 0x78;
        a.r[1] = sp + 0x24;
        f0 = tc_callf(0x8c0612cc, &a);
        f10 = f0;

        f6 = rdf32(r9 + 0xcc);
        f9 = rdf32(sp + 0x24);
        f5 = rdf32(r9 + 0xd0);
        f8 = rdf32(sp + 0x28);
        f7 = rdf32(r9 + 0xd4);
        f4 = rdf32(sp + 0x2c);
        f10 = -f10;
        f0 = f10;
        f7 = f0 * f4 + f7;
        f5 = f0 * f8 + f5;
        f6 = f0 * f9 + f6;
        wrf32(r9 + 0xd4, f7);
        wrf32(r9 + 0xd0, f5);
        wrf32(r9 + 0xcc, f6);

        a.r[0] = r8 + 0x6c;
        a.r[1] = sp + 0x24;
        f0 = tc_callf(0x8c0612cc, &a);
        f10 = f0;

        f5 = rdf32(r9 + 0xc0);
        f8 = rdf32(sp + 0x24);
        f6 = rdf32(r9 + 0xc4);
        f9 = rdf32(sp + 0x28);
        f7 = rdf32(r9 + 0xc8);
        f4 = rdf32(sp + 0x2c);
        f10 = -f10;
        f0 = f10;
        f7 = f0 * f4 + f7;
        f6 = f0 * f9 + f6;
        f5 = f0 * f8 + f5;
        wrf32(r9 + 0xc8, f7);
        wrf32(r9 + 0xc4, f6);
        wrf32(r9 + 0xc0, f5);

        a.r[0] = r8 + 0x6c;
        a.r[1] = sp + 0x3c;
        f0 = tc_callf(0x8c0612cc, &a);
        f10 = f0;

        f9 = rdf32(sp + 0x3c);
        f6 = rdf32(r9 + 0xc0);
        f8 = rdf32(sp + 0x40);
        f5 = rdf32(r9 + 0xc4);
        f4 = rdf32(sp + 0x44);
        f7 = rdf32(r9 + 0xc8);
        f10 = -f10;
        f0 = f10;
        f5 = f0 * f8 + f5;
        f7 = f0 * f4 + f7;
        f6 = f0 * f9 + f6;
        wrf32(r9 + 0xc8, f7);
        wrf32(r9 + 0xc4, f5);
        wrf32(r9 + 0xc0, f6);

        a.r[0] = r8 + 0x54;
        a.r[1] = r13 + 0xd8;
        f0 = tc_callf(0x8c0612cc, &a);
        f10 = f0;

        f7 = rdf32(r9 + 0xa8);
        f8 = rdf32(r13 + 0xd8);
        f6 = rdf32(r9 + 0xac);
        f9 = rdf32(r13 + 0xdc);
        f4 = rdf32(r13 + 0xe0);
        f5 = rdf32(r9 + 0xb0);
        f10 = -f10;
        f0 = f10;
        f5 = f0 * f4 + f5;
        f6 = f0 * f9 + f6;
        f7 = f0 * f8 + f7;
        wrf32(r9 + 0xb0, f5);
        wrf32(r9 + 0xac, f6);
        wrf32(r9 + 0xa8, f7);

        a.r[0] = r8 + 0x54;
        a.r[1] = sp + 0x3c;
        f0 = tc_callf(0x8c0612cc, &a);

        f3 = 0.0f;
        f4 = f0;
        if (f3 > f4) {
            f5 = rdf32(r9 + 0xa8);
            f9 = rdf32(sp + 0x3c);
            f6 = rdf32(r9 + 0xac);
            f8 = rdf32(sp + 0x40);
            f10 = f4;
            f4 = rdf32(sp + 0x44);
            f7 = rdf32(r9 + 0xb0);
            f10 = -f10;
            f0 = f10;
            f6 = f0 * f8 + f6;
            f7 = f0 * f4 + f7;
            f5 = f0 * f9 + f5;
            wrf32(r9 + 0xb0, f7);
            wrf32(r9 + 0xac, f6);
            wrf32(r9 + 0xa8, f5);
        }
    }

    wr32(r9 + 0xe8, rd32(r9 + 0x24));
    wr32(r9 + 0xec, rd32(r9 + 0x28));
    wr32(r9 + 0xf0, rd32(r9 + 0x2c));

    if (q >= 2) {
        wr32(sp + 0x48, rd32(sp + 0x3c));
        wr32(sp + 0x4c, rd32(sp + 0x40));
        wr32(sp + 0x50, rd32(sp + 0x44));

        a.r[0] = sp + 0x48;
        a.r[1] = r13 + 0xd8;
        f0 = tc_callf(0x8c0612cc, &a);
        f10 = f0;

        f7 = rdf32(sp + 0x48);
        f9 = rdf32(r13 + 0xd8);
        f8 = rdf32(r13 + 0xdc);
        f6 = rdf32(sp + 0x4c);
        f5 = rdf32(sp + 0x50);
        f4 = rdf32(r13 + 0xe0);
        f10 = -f10;
        f0 = f10;
        f7 = f0 * f9 + f7;
        f6 = f0 * f8 + f6;
        f5 = f0 * f4 + f5;
        wrf32(sp + 0x50, f5);
        wrf32(sp + 0x4c, f6);
        wrf32(sp + 0x48, f7);

        a.r[0] = sp + 0x48;
        a.r[1] = sp + 0x48;
        (void)tc_call(0x8c0612f4, &a);

        f6 = rdf32(sp + 0x48);
        f5 = rdf32(sp + 0x4c);
        f7 = rdf32(r9 + 0x140);
        f4 = rdf32(sp + 0x50);
        f5 = f5 * f7;
        f4 = f4 * f7;
        f6 = f6 * f7;
        wrf32(sp + 0x20, f4);
        wrf32(sp + 0x1c, f5);
        wrf32(sp + 0x18, f6);

        f5 = rdf32(r9 + 0xa8);
        f7 = rdf32(r9 + 0x124);
        f6 = rdf32(r9 + 0xac);
        f4 = rdf32(r9 + 0xb0);
        f5 = f5 * f7;
        f6 = f6 * f7;
        f4 = f4 * f7;
        wrf32(sp + 0x14, f4);
        wrf32(sp + 0x10, f6);
        wrf32(sp + 0x0c, f5);

        f9 = rdf32(sp + 0x0c);
        f5 = rdf32(sp + 0x18);
        f8 = rdf32(sp + 0x10);
        f7 = rdf32(sp + 0x1c);
        f5 = f5 - f9;
        f4 = rdf32(sp + 0x14);
        f6 = rdf32(sp + 0x20);
        f7 = f7 - f8;
        f6 = f6 - f4;
        f4 = 1.0f;
        wrf32(sp + 0x20, f6);
        wrf32(sp + 0x1c, f7);
        wrf32(sp + 0x18, f5);
        f3 = rdf32(sp + 0x08);
        f4 = f4 / f3;

        a.r[0] = r9 + 0x9c;
        a.r[1] = sp + 0x18;
        a.fr[0] = f4;
        (void)tc_call(0x8c03bf16, &a);

        f5 = rdf32(r9 + 0xcc);
        f6 = rdf32(r9 + 0xd0);
        f4 = rdf32(r9 + 0xd4);
        f7 = c_b;
        f6 = f6 * f7;
        f5 = f5 * f7;
        f4 = f4 * f7;
        wrf32(r9 + 0xbc, f4);
        wrf32(r9 + 0xb8, f6);
        wrf32(r9 + 0xb4, f5);

        a.r[0] = sp + 0x18;
        a.r[1] = r13 + 0xd8;
        a.fr[0] = rdf32(r9 + 0x144);
        (void)tc_call(0x8c03befc, &a);

        f2 = rdf32(r9 + 0x140);
        f3 = 0.0f;
        if (f2 == f3) {
            f4 = c_d;
        } else {
            f4 = c_c;
        }

        a.r[0] = r9 + 0xb4;
        a.r[1] = sp + 0x18;
        a.fr[0] = f4;
        (void)tc_call(0x8c03bf16, &a);
    } else {
        flag = rd32(r13 + 0x218);
        wr32(sp + 4, flag);

        go = 0;
        if ((flag & 0x1cu) != 0) {
            go = 1;
        } else if ((flag & 3u) != 0) {
            a.r[0] = sp + 0x30;
            a.r[1] = r13 + 0xd8;
            f0 = tc_callf(0x8c0612cc, &a);
            if (f0 < 0.0f) {
                f0 = -f0;
            }
            if (c_e > f0) {
                go = 1;
            }
        }

        if (go != 0) {
            if ((rd32(p + 0x64) & 0x100u) == 0) {
                wr32(r13 + 0x21c, rd32(0x8c0a76c4u) + 1000u);
                wr32(p + 0x64, rd32(p + 0x64) | 0x100u);
            }
        }
    }

    wr32(r9 + 0x110, 0);
}
