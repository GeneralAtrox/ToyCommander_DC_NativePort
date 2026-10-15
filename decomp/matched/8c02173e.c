#include "tc_rt.h"

u32 fn_8c02173e(s32 param_1)
{
    /* r15 after sts.l PR,@-r15 and add #-0x8,r15 */
    u32 sp = 0x8cffdff4u;
    u32 r4;
    u32 g;
    u32 tbl;
    u32 ent;
    s32 v;
    u32 a;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    if (param_1 == 0) {
        return 0;
    }
    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    g = rd32(0x8c0c78a0u);
    tbl = rd32(g + 0x1c8u);
    ent = rd32(tbl + ((r4 - 1u) << 2));
    v = (s32)rd32(rd32(ent + 0x100u));
    if (v > 2) {
        a = rd32(ent + 0x108u);
        wr32(sp + 4u, a);
        args.r[0] = a;
        args.r[1] = 0u;
        args.r[2] = sp;
        args.r[3] = 0u;
        (void)tc_call(0x8c0624fau, &args);
        return rd32(sp);
    }
    return 0;
}
