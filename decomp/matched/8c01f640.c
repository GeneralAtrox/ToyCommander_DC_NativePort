#include "tc_rt.h"

void fn_8c01f640(s32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The original pushes r13 and PR at E-4 and E-8
       (the caller's values, not visible here), then sets r15 = E-16. The spill
       slots used below are E-16 (param_3) and E-12 (uVar1). */
    const u32 frame = 0x8cffdff0u;
    u32 r4;
    u32 base;
    u32 entry;
    u32 uVar1;
    u32 t;
    u32 v;
    f32 fr0;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };

    /* mov.l r5,@r15 sits in the delay slot of bt/s, so it always runs. */
    wr32(frame, (u32)param_3);
    if (param_2 == 0) {
        return;
    }
    r4 = (u32)param_2;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    base = rd32(rd32(0x8c0c78a0u) + 456u);
    entry = rd32(base + ((r4 - 1u) << 2));
    if (rd32(rd32(entry + 256u)) != 3u) {
        return;
    }
    uVar1 = rd32(entry + 264u);
    wr32(frame + 4u, uVar1);

    /* jsr 0x8c0611d0: r4 = (param_3 + (param_3 < 0)) >> 1, arithmetic shift
       (addc in the delay slot, shar in the delay slot of jsr). */
    t = (u32)param_3 + ((param_3 < 0) ? 1u : 0u);
    args.r[0] = (u32)((s32)t >> 1);
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    fr0 = tc_callf(0x8c0611d0u, &args);

    /* jsr 0x8c053e84: fr4 = fr0 (result of the previous call), r4 = uVar1. */
    args.r[0] = uVar1;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = fr0;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c053e84u, &args);

    /* jsr 0x8c0446e4: r4 = entry + 164 (add in the delay slot). */
    args.r[0] = entry + 164u;
    args.fr[0] = 0.0f;
    tc_call(0x8c0446e4u, &args);

    /* *(entry + 100) |= 0x400 */
    v = rd32(entry + 100u);
    wr32(entry + 100u, v | 0x400u);
}
