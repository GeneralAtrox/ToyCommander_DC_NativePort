#include "tc_rt.h"

void fn_8c04df58(void)
{
    TcArgs args = {{0}};
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;

    a = rd32(0x8c0dfb4c);
    if (a != 0) {
        b = rd32(0x8c0a7588);
        if (b != 0) {
            args.r[0] = a;
            (void)tc_call(0x8c06e298, &args);
            wr32(0x8c0a7588, 0);
        } else {
            c = rd32(0x8c0a758c);
            args.r[0] = a;
            if (c != 0) {
                (void)tc_call(0x8c04d9de, &args);
            } else {
                (void)tc_call(0x8c04f854, &args);
            }
        }
        wr32(0x8c0dfb4c, 0);
    }

    d = rd32(0x8c0dfb40);
    if (d != 0) {
        args.r[0] = d;
        (void)tc_call(0x8c04f102, &args);
        wr32(0x8c0dfb40, 0);
    }

    e = rd32(0x8c0dfb3c);
    if (e != 0) {
        args.r[0] = e;
        (void)tc_call(0x8c06e926, &args);
        wr32(0x8c0dfb3c, 0);
    }

    f = rd32(0x8c0dfb44);
    if (f != 0) {
        args.r[0] = f;
        (void)tc_call(0x8c04f102, &args);
        wr32(0x8c0dfb44, 0);
    }

    wr32(0x8c0dfa38, 0);
}
