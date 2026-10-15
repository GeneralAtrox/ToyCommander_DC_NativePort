#include "tc_rt.h"

u32 fn_8c0360ce(s32 param_2)
{
    u32 r12;
    u32 r13;
    u32 flags;
    u32 r4v;
    u32 kind;
    u32 off;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    TcArgs args;

    r12 = (u32)param_2;
    r13 = r12 + 0x254u;

    flags = rd32(r13 + 4u);
    if ((flags & 1u) == 0u) {
        return 0u;
    }

    flags = rd32(r13 + 4u);
    if ((flags & 0x20u) == 0u) {
        args.r[0] = r12;
        args.r[1] = r13;
        args.r[2] = rd32(r12 + 0x108u);
        args.r[3] = 0u;
        tc_call(0x8c048bccu, &args);
    } else {
        args.r[0] = r12;
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        tc_call(0x8c03583cu, &args);
    }

    flags = rd32(r13 + 4u);
    if ((flags & 4u) == 0u) {
        return 1u;
    }

    if ((rd32(r12 + 0x64u) & 0x80u) != 0u && (rd32(r13 + 4u) & 0x40u) == 0u) {
        r4v = rd32(r12 + 0x10cu);
        fr4 = rdf32(r4v + 0x17cu);
        kind = rd32(rd32(r12 + 0x100u));

        if (kind == 10u) {
            fr3 = 0.0f;
            if (fr3 > fr4) {
                off = 0x2ccu;
            } else {
                off = 0x2d0u;
            }
            fr2 = rdf32(r4v + off);
            fr4 = fr4 * fr2;
            wrf32(r13 + 0x28u, fr4);
        } else if (kind == 11u) {
            fr3 = 0.0f;
            if (fr3 > fr4) {
                wrf32(r13 + 0x28u, fr3);
            } else {
                fr2 = rdf32(r4v + 0x2e0u);
                fr4 = fr4 * fr2;
                wrf32(r13 + 0x28u, fr4);
            }
        } else if (kind == 12u) {
            fr3 = 0.0f;
            if (fr3 > fr4) {
                off = 0x2f0u;
            } else {
                off = 0x2f4u;
            }
            fr2 = rdf32(r4v + off);
            fr4 = fr4 * fr2;
            wrf32(r13 + 0x28u, fr4);
        }
    }

    args.r[0] = r12;
    args.r[1] = r13;
    args.r[2] = 0u;
    args.r[3] = 0u;
    tc_call(0x8c048facu, &args);

    fr3 = 0.0f;
    fr2 = rdf32(r13 + 0x28u);
    if (fr2 != fr3) {
        wr32(r12 + 0x68u, rd32(r12 + 0x68u) | 2u);
    }
    return 1u;
}
