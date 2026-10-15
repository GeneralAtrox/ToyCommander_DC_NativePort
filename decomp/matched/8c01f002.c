#include "tc_rt.h"

/* Calls a callee with three integer arguments (r4..r6). The stack words are the frame at sp. */
static u32 call_args(u32 target, u32 sp, u32 a0, u32 a1, u32 a2)
{
    TcArgs args;
    u32 i;

    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    return tc_call(target, &args);
}

void fn_8c01f002(s32 param_r4, f32 param_fr4)
{
    /* r15 after the prologue: entry 0x8cffe000 less the 32-byte frame */
    const u32 sp = 0x8cffdfe0u;
    u32 r4 = (u32)param_r4;
    u32 obj;
    u32 q;
    u32 r4b = 0u;
    s32 cnt;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wrf32(sp, param_fr4);
    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    obj = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + ((r4 - 1u) << 2));
    q = rd32(obj + 264u);
    cnt = (s32)rd32(rd32(obj + 256u));
    if (cnt < 2) {
        return;
    }
    if (cnt < 5) {
        fr3 = rdf32(sp);
        wrf32(q + 0x24u, fr3);
    } else {
        u32 rr = q + 0x24u;

        if ((rd32(q + 0x30u) & 1u) != 0u) {
            r4b = 1u;
            if (rd32(q + 0x34u) != 0u && (rd8(q + 0x30u) & 1u) != 0u) {
                call_args(0x8c062d38u, sp, sp + 4u, q, rd32(q + 0x34u) + 0xcu);
                fr6 = rdf32(rr);
                fr8 = rdf32(sp + 4u);
                fr7 = rdf32(rr + 4u);
                fr9 = rdf32(sp + 8u);
                fr6 = fr6 - fr8;
                fr5 = rdf32(rr + 8u);
                fr4 = rdf32(sp + 12u);
                fr7 = fr7 - fr9;
                fr5 = fr5 - fr4;
                wrf32(rr + 8u, fr5);
                wrf32(rr + 4u, fr7);
                wrf32(rr, fr6);
                wr32(q + 0x30u, rd32(q + 0x30u) & 0xfffffffeu);
            }
        }
        fr3 = rdf32(sp);
        wrf32(q + 0x24u, fr3);
        if (r4b != 0u && rd32(q + 0x34u) != 0u && (rd8(q + 0x30u) & 1u) == 0u) {
            call_args(0x8c062d38u, sp, sp + 4u, q, rd32(q + 0x34u) + 0xcu);
            fr6 = rdf32(rr);
            fr8 = rdf32(sp + 4u);
            fr5 = rdf32(rr + 4u);
            fr9 = rdf32(sp + 8u);
            fr6 = fr6 + fr8;
            fr7 = rdf32(rr + 8u);
            fr4 = rdf32(sp + 12u);
            fr5 = fr5 + fr9;
            fr7 = fr7 + fr4;
            wrf32(rr + 8u, fr7);
            wrf32(rr + 4u, fr5);
            wrf32(rr, fr6);
            wr32(q + 0x30u, rd32(q + 0x30u) | 1u);
        }
    }

    wr32(obj + 0x68u, rd32(obj + 0x68u) | 0x10u);
    if ((rd32(obj + 0x64u) & 0x10u) == 0u) {
        call_args(0x8c04472au, sp, obj + 164u, 0u, 0u);
    }
}
