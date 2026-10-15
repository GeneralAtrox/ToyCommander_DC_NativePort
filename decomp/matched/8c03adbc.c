#include "tc_rt.h"

void fn_8c03adbc(s32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 base = (u32)param_r4;
    u32 frame = 0x8cffdfd4u;
    u32 count = rd32(base + 0x9c);
    u32 saved;
    u32 ptr;
    u32 elem;
    u32 link;
    u32 node;
    u32 cell;
    u32 n;
    u32 g2;
    u32 x;
    u32 r4v;
    u32 r5v;
    u32 r6v;
    u32 t;
    s32 conv;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fl0;
    f32 fl4;

    if (count == 0) {
        return;
    }

    saved = rd32(base + 0x84);
    wr32(frame + 0xc, saved);
    fr3 = rdf32(0x8c03aebc);
    fr2 = rdf32(base + 0x7c);
    fr2 = fr2 + fr3;
    fl0 = fr2;
    wrf32(frame, fl0);
    fr2 = rdf32(0x8c03aec0);
    fl4 = rdf32(base + 0x80);
    fl4 = fl4 + fr2;
    wrf32(frame + 4, fl4);

    ptr = base + 0xa0u + ((count - 1u) << 2);
    wr32(frame + 8, ptr);

    while ((s32)count > 0) {
        ptr = rd32(frame + 8);
        elem = rd32(ptr);
        link = rd32(elem + 0x10c);
        args.r[0] = 0x8c0fc4dcu;
        tc_call(0x8c0553fcu, &args);

        if (rd32(link + 0x150) == 1) {
            node = rd32(link + 0x20c);
            if (node != 0 && (rd32(node + 0x48) & 0x2000u) != 0) {
                cell = rd32(node + 0x80);
                n = rd32(cell + 0x14);

                if ((s32)n > 0) {
                    g2 = rd32(0x8c0a76c4u);
                    if ((rd32(elem + 0x64) & 2u) != 0) {
                        r4v = 0x80ff0000u;
                        r5v = r4v;
                    } else if ((rd32(elem + 0x64) & 0x4000u) != 0) {
                        x = rd32(elem);
                        fr4 = rdf32(0x8c03aed4);
                        g2 = g2 - x;
                        fr3 = (f32)(s32)g2;
                        if ((s32)g2 < 0) {
                            fr2 = 4294967296.0f;
                            fr3 = fr3 + fr2;
                        }
                        fr3 = fr3 * fr4;
                        conv = sh4_ftrc(fr3);
                        r6v = (u32)conv;
                        r6v = 0u - r6v;
                        r6v = r6v + 0xffu;
                        r4v = 0xff000000u;
                        r5v = ((r6v & 0xffu) << 16) | r4v;
                    } else {
                        if (elem != saved) {
                            r4v = 0xc8ffffffu;
                            r5v = r4v;
                        } else if (rd32(base + 8) != 0) {
                            r4v = 0xffffffffu;
                            r5v = r4v;
                        } else {
                            args.r[0] = ((((g2 << 2) + g2) << 2) << 2);
                            fr0 = tc_callf(0x8c0611c8u, &args);
                            fr3 = rdf32(0x8c03af6c);
                            fr0 = fr0 * fr3;
                            conv = sh4_ftrc(fr0);
                            r6v = (u32)conv + 159u;
                            r4v = 0x00ffffffu;
                            r5v = ((r6v & 0xffu) << 24) | r4v;
                        }
                    }

                    t = rd32(base + 8);
                    if (t == 0) {
                        args.r[0] = n;
                        args.r[1] = r5v;
                        args.fr[0] = fl0;
                        args.fr[1] = fl4;
                        tc_call(0x8c015df6u, &args);
                    } else if ((rd32(0x8c0a76c4u) & 0x200u) != 0) {
                        args.r[0] = n;
                        args.r[1] = r5v;
                        args.fr[0] = fl0;
                        args.fr[1] = fl4;
                        tc_call(0x8c015df6u, &args);
                    }
                }

                fr4 = rdf32(0x8c03af7c);
                fr3 = fl0;
                fr3 = fr3 - fr4;
                fl0 = fr3;
                wrf32(frame, fl0);
            }
        }

        ptr = ptr - 4u;
        wr32(frame + 8, ptr);
        count = count - 1u;
    }
}
