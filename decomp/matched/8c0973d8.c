#include "tc_rt.h"

u32 fn_8c0973d8(u32 param_1)
{
    TcArgs a = {0};
    TcArgs b = {0};
    TcArgs c = {0};
    TcArgs d = {0};
    TcArgs e = {0};
    u32 r14 = param_1;
    u32 r0;
    u32 r2;

    wr32(r14 + 0x74, 0xffffffffu);
    wr32(r14 + 0x70, 0xffffffffu);

    a.r[0] = rd32(r14 + 0x1dc);
    a.r[1] = 0;
    r0 = tc_call(0x8c09932e, &a);
    wr32(r14, r0);
    if (r0 == 0) {
        return 0xffffffffu;
    }

    b.r[0] = rd32(r14);
    b.r[1] = rd32(r14 + 0x214);
    (void)tc_call(0x8c09940c, &b);

    c.r[0] = r14 + 0xbc;
    c.r[1] = rd32(r14);
    r0 = tc_call(0x8c099098, &c);
    wr32(r14 + 4, r0);
    if (r0 != 0) {
        d.r[0] = rd32(r14 + 4);
        d.r[1] = 0;
        d.r[2] = 1;
        d.r[3] = 2;
        r0 = tc_call(0x8c09913c, &d);
        wr32(r14 + 8, r0);

        e.r[0] = rd32(r14 + 4);
        e.r[1] = 0;
        e.r[2] = 1;
        e.r[3] = 1;
        r2 = tc_call(0x8c09913c, &e);
        wr32(r14 + 0x14, r2);
        wr32(r14 + 0x10, 0);
        wr32(r14 + 0x1c, 0);
        return 0;
    }

    a.r[0] = rd32(r14);
    a.r[1] = 0;
    (void)tc_call(0x8c0993d8, &a);
    return 0xffffffffu;
}
