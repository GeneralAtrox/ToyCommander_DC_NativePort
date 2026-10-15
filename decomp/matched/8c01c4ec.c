#include "tc_rt.h"

/* Empty argument block with only r4 set: both callees take just the pointer in r4. */
static TcArgs call_args(u32 r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = r4;
    return args;
}

u32 fn_8c01c4ec(u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 16. Local slot at +0, float slot at +4. */
    u32 slot = 0x8cffdff0u;
    u32 a;
    s16 sval;
    u32 first;
    u32 second;
    f32 ff_first;
    f32 ff_second;
    f32 fr3;
    TcArgs args;

    a = rd32(param_2);
    a = (a + 1u) & 0xfffffffeu;
    wr32(slot, a);
    wr32(param_2, a);
    sval = (s16)rd16(a);
    wr16(slot, (u16)sval);
    wr32(param_2, rd32(param_2) + 2u);

    if ((s32)sval == 196) {
        args = call_args(param_2);
        first = tc_call(0x8c01ca2cu, &args);
        wr32(slot, first);
        second = tc_call(0x8c01ca2cu, &args);
        first = rd32(slot);
        return ((s32)first > (s32)second) ? 0u : 1u;
    }

    args = call_args(param_2);
    ff_first = tc_callf(0x8c01c0e8u, &args);
    wrf32(slot + 4u, ff_first);
    ff_second = tc_callf(0x8c01c0e8u, &args);
    fr3 = rdf32(slot + 4u);
    return (fr3 > ff_second) ? 0u : 1u;
}
