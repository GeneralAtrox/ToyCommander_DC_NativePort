#include "tc_rt.h"

s32 fn_8c05327c(u32 param_1)
{
    u32 r13;
    u32 p;
    u32 d = 0x8c0fc3fc;
    u32 q;
    u32 x;
    u32 flags;
    u32 i;
    u32 v;
    u32 w;
    f32 c = 0.0f;
    f32 omc;

    wr32(0x8c0fc3c0, 0);
    wr16(0x8c0fc3a0, rd16(param_1 + 8));
    r13 = rd32(param_1 + 4);
    p = rd32(0x8c0fc3a8);

    if (p != 0 && rdf32(0x8c0fc3ac) > 0.0f && rd32(p) != 0) {
        f32 cv = rdf32(0x8c0fc3ac);
        c = (cv > 1.0f) ? 1.0f : cv;

        /* copy 13 words from the source block into 0x8c0fc3fc */
        q = rd32(param_1);
        for (i = 0; i < 0x30; i += 8) {
            u32 v0 = rd32(q + i);
            u32 v1 = rd32(q + i + 4);
            wr32(d + i, v0);
            wr32(d + i + 4, v1);
        }
        v = rd32(q + 0x30);
        wr32(d + 0x30, v);
        wr32(0x8c0fc398, d);

        /* LAB_8c053356: blend block 1 (bit 0 of flags) */
        p = rd32(0x8c0fc3a8);
        flags = rd8(p);
        if ((flags & 1) != 0) {
            if (r13 == 0 || (rd8(d) & 0x10) != 0) {
                f32 a8 = rdf32(p + 4);
                f32 b7 = rdf32(d + 4);
                f32 a9 = rdf32(p + 8);
                f32 b6 = rdf32(d + 8);
                f32 a4 = rdf32(p + 12);
                f32 b5 = rdf32(d + 12);
                f32 t8 = a8 - b7;
                f32 t9 = a9 - b6;
                f32 t4 = a4 - b5;
                f32 n7 = b7 + c * t8;
                f32 n6 = b6 + c * t9;
                f32 n5 = b5 + c * t4;
                wrf32(d + 12, n5);
                wrf32(d + 8, n6);
                wrf32(d + 4, n7);
            } else {
                v = rd32(p + 4);
                w = rd32(p + 8);
                wr32(d + 4, v);
                wr32(d + 8, w);
                v = rd32(p + 12);
                wr32(d + 12, v);
            }
        }

        /* blend block 2 (bit 1 of flags) */
        p = rd32(0x8c0fc3a8);
        flags = rd8(p);
        if ((flags & 2) != 0) {
            if (r13 == 0 || (rd8(d) & 0x10) != 0) {
                f32 a9 = rdf32(p + 0x10);
                f32 b6 = rdf32(d + 0x10);
                f32 a8 = rdf32(p + 0x14);
                f32 b7 = rdf32(d + 0x14);
                f32 a4 = rdf32(p + 0x18);
                f32 b5 = rdf32(d + 0x18);
                f32 t9 = a9 - b6;
                f32 t8 = a8 - b7;
                f32 t4 = a4 - b5;
                f32 n6 = b6 + c * t9;
                f32 n7 = b7 + c * t8;
                f32 n5 = b5 + c * t4;
                wrf32(d + 0x18, n5);
                wrf32(d + 0x14, n7);
                wrf32(d + 0x10, n6);
            } else {
                v = rd32(p + 0x10);
                w = rd32(p + 0x14);
                wr32(d + 0x10, v);
                wr32(d + 0x14, w);
                v = rd32(p + 0x18);
                wr32(d + 0x18, v);
            }
        }

        omc = 1.0f - c;

        /* blend block 3 (bit 2 of flags) */
        p = rd32(0x8c0fc3a8);
        flags = rd8(p);
        if ((flags & 4) != 0) {
            if ((rd8(d) & 4) == 0) {
                f32 e5 = rdf32(p + 0x1c);
                f32 e6 = rdf32(p + 0x20);
                f32 e4 = rdf32(p + 0x24);
                f32 v5 = e5 * c;
                f32 v6 = e6 * c;
                f32 v4 = e4 * c;
                wrf32(d + 0x24, v4);
                wrf32(d + 0x20, v6);
                wrf32(d + 0x1c, v5);
                wrf32(d + 0x28, rdf32(p + 0x28));
            } else {
                f32 a8 = rdf32(p + 0x1c);
                f32 b6 = rdf32(d + 0x1c);
                f32 a9 = rdf32(p + 0x20);
                f32 b7 = rdf32(d + 0x20);
                f32 a4 = rdf32(p + 0x24);
                f32 b5 = rdf32(d + 0x24);
                f32 t8 = a8 - b6;
                f32 t9 = a9 - b7;
                f32 t4 = a4 - b5;
                f32 n6 = b6 + c * t8;
                f32 n7 = b7 + c * t9;
                f32 n5 = b5 + c * t4;
                f32 f3;
                f32 f2;
                wrf32(d + 0x24, n5);
                wrf32(d + 0x20, n7);
                wrf32(d + 0x1c, n6);
                f3 = rdf32(p + 0x28);
                f3 = f3 * c;
                f2 = rdf32(d + 0x28);
                f3 = f3 + omc * f2;
                wrf32(d + 0x28, f3);
            }
        }

        /* blend block 4 (bit 3 of flags) */
        p = rd32(0x8c0fc3a8);
        flags = rd8(p);
        if ((flags & 8) != 0) {
            if ((rd8(d) & 8) == 0) {
                wrf32(d + 0x2c, 1.0f);
            }
            p = rd32(0x8c0fc3a8);
            {
                f32 f3 = rdf32(p + 0x2c);
                f32 f2;
                f3 = f3 * c;
                f2 = rdf32(d + 0x2c);
                f3 = f3 + omc * f2;
                wrf32(d + 0x2c, f3);
            }
        }

        /* blend block 5 (bit 4 of flags) */
        p = rd32(0x8c0fc3a8);
        flags = rd8(p);
        if ((flags & 0x10) != 0) {
            if ((rd8(d) & 0x10) == 0) {
                wrf32(d + 0x30, 1.0f);
            }
            p = rd32(0x8c0fc3a8);
            {
                f32 f3 = rdf32(p + 0x30);
                f32 f2;
                f3 = f3 * c;
                f2 = rdf32(d + 0x30);
                f3 = f3 + omc * f2;
                wrf32(d + 0x30, f3);
            }
        }

        /* LAB_8c053478: OR the first word of the source into the destination */
        v = rd32(d);
        p = rd32(0x8c0fc3a8);
        v = v | rd32(p);
        wr32(d, v);
    } else {
        wr32(0x8c0fc398, rd32(param_1));
    }

    /* LAB_8c053482 */
    wrf32(0x8c0fc3b0, 1.0f);
    wr32(0x8c0fc3b4, 0xff000000);
    wr32(0x8c0fc3b8, 0);

    x = rd32(0x8c0fc398);
    if ((rd8(x) & 8) != 0) {
        f32 alpha = rdf32(x + 0x2c);
        f32 k1 = rdf32(0x8c053514);
        if (k1 > alpha) {
            f32 k2;
            wrf32(0x8c0fc3b0, alpha);
            k2 = rdf32(0x8c053518);
            if (alpha > k2) {
                f32 k3 = rdf32(0x8c05351c);
                f32 m = alpha * k3;
                s32 t = sh4_ftrc(m);
                wr32(0x8c0fc3b4, (u32)t << 24);
            } else {
                wr32(0x8c0fc3b4, 0);
            }
            wr32(0x8c0fc3b8, 2);
        }
    }

    /* LAB_8c0534d2 */
    w = rd16(0x8c0fc3a0);
    w = 8 & w;
    if (r13 != 0) {
        if (w != 0) {
            wr32(0x8c0fc3ec, 0x8c07517e);
        } else {
            x = rd32(rd32(0x8c0fc398));
            if ((x & 0x10) != 0) {
                wr32(0x8c0fc3ec, 0x8c075036);
            } else {
                wr32(0x8c0fc3ec, 0x8c07519c);
            }
        }
    } else {
        if (w != 0) {
            wr32(0x8c0fc3e8, 0x8c075024);
        } else {
            wr32(0x8c0fc3e8, 0x8c074f52);
        }
    }

    return (s32)r13;
}
