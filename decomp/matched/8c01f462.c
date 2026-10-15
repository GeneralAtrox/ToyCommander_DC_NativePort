#include "tc_rt.h"

f32 fn_8c01f462(s32 param_r4)
{
    /* r15 at entry is not visible through tc_rt.h; the harness stack top is 0x8cffe000. */
    u32 sp = 0x8cffe000u;
    u32 p = (u32)param_r4;
    u32 a;
    u32 base;
    u32 rec;
    u32 idx;
    u32 r5;
    u32 r3;
    TcArgs args = {0};

    /* sts.l PR,@-r15 ; add #-0x10,r15 */
    sp = sp - 4u;
    sp = sp - 16u;
    if (p == 0u) {
        return 0.0f;
    }
    if (p == 0xffffffffu) {
        p = rd32(0x8c0a72bcu);
    }
    a = rd32(0x8c0c78a0u);
    idx = (p - 1u) << 2;
    base = rd32(a + 456u);
    rec = rd32(base + idx);
    r5 = rd32(rec + 264u);
    r3 = rd32(rd32(rec + 256u));
    if ((s32)r3 < 2) {
        return 0.0f;
    }
    r3 = rd32(rec + 256u);
    if ((s32)rd32(r3) < 5) {
        return rdf32(r5 + 0x28u);
    }
    r3 = rd32(rec + 264u);
    wr32(sp, r3);
    args.r[0] = sp + 4u;
    args.r[1] = r3;
    (void)tc_call(0x8c01ead8u, &args);
    return rdf32(sp + 8u);
}
