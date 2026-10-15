#include "tc_rt.h"

void fn_8c0289a4(void)
{
    u32 sp = 0x8cffdfcc; /* r15 after the prologue: 0x8cffe000 - 0x1c - 0x18 */
    u32 r0;
    u32 r12 = 2;
    u32 r13 = 0x8c0d20ac;
    f32 f3;
    f32 f4;
    f32 f5;

    wr32(sp + 16, rd32(0x8c09f950));
    wr32(sp + 20, rd32(0x8c09f954));
    wr32(sp, 0x8c0d3754);

    do {
        TcArgs a = {0};

        r0 = tc_call(rd32(0x8c0fc460), &a);
        if (r0 != 0) {
            TcArgs b = {0};
            TcArgs c = {0};
            TcArgs d = {0};
            TcArgs e = {0};
            TcArgs g = {0};

            wr32(sp + 4, 0xff1031c9);
            f3 = rdf32(0x8c028a88);
            wrf32(sp + 12, f3);
            f3 = rdf32(0x8c028a8c);
            wrf32(sp + 8, f3);

            b.r[0] = 0x8c0fc4ec;
            tc_call(0x8c0553fc, &b);

            f5 = rdf32(sp + 12);
            f4 = rdf32(sp + 8);
            c.r[0] = sp + 16;
            c.r[1] = 0xffb9bcdc;
            c.r[2] = rd32(sp + 4);
            c.r[3] = 0xff04192e;
            c.fr[0] = f4;
            c.fr[1] = f5;
            tc_call(0x8c029034, &c);

            wr32(sp - 4, 1);
            wr32(sp - 8, 0xffff6600);
            d.r[0] = rd32(rd32(sp));
            d.r[1] = 0;
            d.r[2] = 1;
            d.r[3] = 0xffffe700;
            d.fr[0] = 1.0f;
            d.fr[1] = rdf32(0x8c028aa4);
            d.fr[2] = rdf32(0x8c028aa0);
            d.fr[3] = rdf32(0x8c028a9c);
            d.s[0] = rd32(sp - 8);
            d.s[1] = rd32(sp - 4);
            tc_call(0x8c02872c, &d);

            e.r[0] = r13;
            e.r[1] = rd32(r13 + 0x10);
            e.r[2] = 0xffffffff;
            e.r[3] = 0;
            e.fr[0] = rdf32(0x8c028ab0);
            e.fr[1] = 0.0f;
            e.fr[2] = rdf32(0x8c028aac);
            e.fr[3] = rdf32(0x8c028aa8);
            e.fr[4] = rdf32(0x8c028a9c);
            tc_call(0x8c029308, &e);

            tc_call(rd32(0x8c0fc464), &g);
        }
        r12 = r12 - 1;
    } while (r12 != 0);
}
