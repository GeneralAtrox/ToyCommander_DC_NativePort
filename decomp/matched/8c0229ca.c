#include "tc_rt.h"

/* Argument block for a call: r4..r7 and fr4..fr11. The original sets only fr4 and fr5
 * before these calls, so fr6..fr11 are zero. */
static void set_call_args(TcArgs *args, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    args->fr[0] = fr4;
    args->fr[1] = fr5;
    args->fr[2] = 0.0f;
    args->fr[3] = 0.0f;
    args->fr[4] = 0.0f;
    args->fr[5] = 0.0f;
    args->fr[6] = 0.0f;
    args->fr[7] = 0.0f;
}

void fn_8c0229ca(u32 param_r4, s32 param_r5, s32 param_r6, s32 param_r7, f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    u32 idx;
    u32 slot;
    u32 link;
    f32 val;

    idx = rd32(0x8c0a5a90u);
    if ((s32)idx >= 8) {
        return;
    }

    slot = 0x8c0c838cu + idx * 0x58u;

    set_call_args(&args, slot, param_r4, (u32)param_r6, (u32)param_r7, param_fr4, param_fr5);
    if (tc_call(0x8c022634u, &args) == 0) {
        return;
    }

    if (param_r5 == 0) {
        wr32(slot + 0x24u, 0);
    } else {
        set_call_args(&args, slot + 0x14u, (u32)param_r5, (u32)param_r6, (u32)param_r7, param_fr4, param_fr5);
        if (tc_call(0x8c022634u, &args) == 0) {
            return;
        }
    }

    link = rd32(slot + 0x10u);
    if (link != 0) {
        val = rdf32(link + 0x28u);
    } else {
        val = 0.0f;
    }
    wrf32(slot + 0x30u, val);

    link = rd32(slot + 0x10u);
    if (link != 0) {
        val = rdf32(link + 0x2cu);
    } else {
        val = 0.0f;
    }
    wrf32(slot + 0x34u, val);

    wrf32(slot + 0x28u, (f32)param_r6);
    wrf32(slot + 0x2cu, (f32)param_r7);
    wrf32(slot + 0x38u, param_fr4);
    wrf32(slot + 0x3cu, param_fr5);
    wrf32(slot + 0x40u, param_fr5);
    wr32(slot + 0x48u, 0xffffffffu);
    wr32(slot + 0x54u, 0);
    wr32(slot + 0x50u, 0);
    wr32(slot + 0x4cu, 0);

    wr32(0x8c0a5aa8u, 2);
    wr32(0x8c0a5aa4u, rd32(0x8c0a5a90u));
    wr32(0x8c0a5a90u, rd32(0x8c0a5a90u) + 1u);
}
