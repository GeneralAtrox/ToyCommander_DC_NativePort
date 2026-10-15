#include "tc_rt.h"

f32 fn_8c047e14(s32 param_r4, s32 param_r5)
{
    TcArgs args;
    u32 frame;
    u32 obj;
    u32 r1;
    u32 r3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* r15 after the prologue (entry sp - 0x40). The harness does not pass sp. */
    frame = 0x8cffdfc0u;

    args.r[0] = (u32)param_r4;
    args.r[1] = (u32)param_r5;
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
    wr32(frame, (u32)param_r4);
    tc_call(0x8c044860u, &args);

    r3 = rd32(frame);
    obj = rd32(rd32(frame) + 0x108u);
    wr32(frame + 4u, r3);
    r3 = rd32(obj + 0x28u);
    r1 = rd32(obj + 0x24u);
    wr32(frame + 8u, r1);
    wr32(frame + 12u, r3);
    r3 = 0u;
    r1 = rd32(obj + 0x2cu);
    wr32(frame + 16u, r1);
    fr4 = rdf32(0x8c047f04u);
    wrf32(frame + 0x20u, fr4);
    wrf32(frame + 0x24u, fr4);
    wr32(frame + 0x34u, r3);
    fr6 = rdf32((u32)param_r5 + 0x1cu);
    fr5 = rdf32((u32)param_r5 + 0x10u);
    fr4 = rdf32((u32)param_r5 + 4u);

    args.r[0] = frame + 0x14u;
    args.r[1] = (u32)param_r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    tc_call(0x8c0447deu, &args);

    args.r[0] = frame + 0x14u;
    args.r[1] = frame + 0x14u;
    tc_call(0x8c0447ecu, &args);

    args.r[0] = frame + 4u;
    args.r[1] = 0x8c046c6cu;
    tc_call(0x8c0448e4u, &args);

    return rdf32(frame + 0x24u);
}
