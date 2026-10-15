#include "tc_rt.h"

f32 fn_8c047e82(s32 param_r4, u32 param_r5)
{
    /* Frame base: r15 after the prologue (add #-0x3c,r15). */
    u32 sp = 0x8cffdfbcu;
    u32 p;
    u32 src;
    u32 r3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    TcArgs args;

    /* 8c047e82..8c047e8e: spill params, call 8c044860 with no arguments. */
    wr32(sp + 0x00u, (u32)param_r4);
    wr32(sp + 0x04u, param_r5);
    args.r[0] = 0u;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c044860u, &args);

    /* 8c047e90..8c047e9c: reload params, p = *(u32 *)(param_r4 + 0x108). */
    wr32(sp + 0x08u, rd32(sp + 0x00u));
    src = rd32(sp + 0x04u);
    p = rd32(rd32(sp + 0x00u) + 0x108u);

    /* 8c047e9c..8c047eae: copy 12 bytes from *param_r5 into frame at +0xc. */
    r3 = sp + 0x0cu;
    {
        u32 t0 = rd32(src + 0x04u);
        u32 t1 = rd32(src + 0x00u);
        wr32(r3 + 0x00u, t1);
        wr32(r3 + 0x04u, t0);
    }
    wr32(r3 + 0x08u, rd32(src + 0x08u));

    /* 8c047eac..8c047eb8: literal at 0x8c047f18 stored at +0x24 and +0x28. */
    fr4 = rdf32(0x8c047f18u);
    wrf32(sp + 0x24u, fr4);
    wrf32(sp + 0x28u, fr4);
    wr32(sp + 0x38u, 0u);

    /* 8c047ec2..8c047ed0: call 8c0447de(fr4, fr5, fr6, r4 = sp + 0x18). */
    fr6 = rdf32(p + 0x1cu);
    fr5 = rdf32(p + 0x10u);
    fr4 = rdf32(p + 0x04u);
    args.r[0] = sp + 0x18u;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c0447deu, &args);

    /* 8c047ed2..8c047edc: call 8c0447ec(r4 = sp + 0x18, r5 = sp + 0x18). */
    args.r[0] = sp + 0x18u;
    args.r[1] = sp + 0x18u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    tc_call(0x8c0447ecu, &args);

    /* 8c047ede..8c047ee6: call 8c0448e4(r4 = sp + 0x8, r5 = 0x8c046b2a, fr5). */
    args.r[0] = sp + 0x08u;
    args.r[1] = 0x8c046b2au;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = fr5;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c0448e4u, &args);

    /* 8c047ee8..8c047eea: return value is the float at sp + 0x28. */
    return rdf32(sp + 0x28u);
}
