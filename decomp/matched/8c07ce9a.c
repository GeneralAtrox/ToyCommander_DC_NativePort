#include "tc_rt.h"

u32 fn_8c07ce9a(s32 param_1, s32 param_2, s32 param_3)
{
    u32 r11 = (u32)param_1;
    u32 r13 = (u32)param_2;
    u32 r12 = (u32)param_3;
    u32 v;
    f32 fr2;
    f32 fr3;
    TcArgs args;

    if (r13 == 0u) {
        return 0u;
    }

    wr32(0x8c1128ccu, 1u);

    for (;;) {
        if (r12 == 0u) {
            wr32(r13 + 0x14u, rd32(r13 + 0x14u) | 0x400u);
            if (rd32(r11 + 0x10u) == rd32(r13 + 0x1cu)) {
                wr32(r11 + 0x10u, 0xffffffffu);
            }
        } else {
            wr32(r13 + 0x14u, rd32(r13 + 0x14u) & 0xfffffbffu);
        }

        v = rd32(r13 + 0x10u);

        if (v == 0x10u || v == 0x100u || v == 0x800u || v == 0x8000u) {
            if (r12 == 0u) {
                wr32(r13 + 0x68u, rd32(r13 + 0x68u) | 0x400u);
                wr32(r13 + 0xbcu, rd32(r13 + 0xbcu) | 0x400u);
            } else {
                wr32(r13 + 0x68u, rd32(r13 + 0x68u) & 0xfffffbffu);
                wr32(r13 + 0xbcu, rd32(r13 + 0xbcu) & 0xfffffbffu);
            }
            return 1u;
        }

        if (v == 0x1000u) {
            args.r[0] = r11;
            args.r[1] = rd32(r13 + 0x1cu);
            args.r[2] = 0x800u;
            args.r[3] = 0u;
            args.fr[0] = 0.0f;
            args.fr[1] = 0.0f;
            args.fr[2] = 0.0f;
            args.fr[3] = 0.0f;
            args.fr[4] = 0.0f;
            args.fr[5] = 0.0f;
            args.fr[6] = 0.0f;
            args.fr[7] = 0.0f;
            args.s[0] = 0u;
            args.s[1] = 0u;
            args.s[2] = 0u;
            args.s[3] = 0u;
            args.s[4] = 0u;
            args.s[5] = 0u;
            args.s[6] = 0u;
            args.s[7] = 0u;
            args.rlo[0] = 0u;
            args.rlo[1] = 0u;
            args.rlo[2] = 0u;
            args.rlo[3] = 0u;
            r13 = tc_call(0x8c0770b8u, &args);
            if (r13 != 0u) {
                continue;
            }
            return 1u;
        }

        if (v == 8u) {
            fr3 = rdf32(0x8c07cfc4u);
            fr2 = rdf32(r13 + 0x34u);
            if (fr2 == fr3) {
                if (r12 == 0u) {
                    wr32(r13 + 0x68u, rd32(r13 + 0x68u) | 0x400u);
                } else {
                    wr32(r13 + 0x68u, rd32(r13 + 0x68u) & 0xfffffbffu);
                }
            }
        }

        return 1u;
    }
}
