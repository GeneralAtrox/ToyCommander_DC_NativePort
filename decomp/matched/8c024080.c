#include "tc_rt.h"

void fn_8c024080(s32 param_2, s32 param_3)
{
    u32 r13 = (u32)param_2;
    u32 r5 = (u32)param_3;
    u32 p;
    u32 q;
    u32 k;
    u32 end;
    u32 ret;
    TcArgs args = {0};

    if (r5 >= 16u) {
        return;
    }
    if (r5 < 4u) {
        wr32(0x8c0c7dd4u + r5 * 4u, r13);
        return;
    }
    if (r5 == 4u) {
        if (r13 != rd32(0x8c0a5ad4u) && r13 != 8u) {
            wrf32(0x8cffdff4u, 0.0f);
            args.r[0] = 0x40000007u;
            ret = tc_call(0x8c040ff2u, &args);
            wr32(0x8cffdfecu, 1u);
            args.r[0] = ret;
            args.r[1] = 0u;
            args.r[2] = 0u;
            args.r[3] = 0u;
            args.fr[0] = rdf32(0x8cffdff4u);
            args.s[0] = 1u;
            tc_call(0x8c04ba3a, &args);
        }
        wr32(0x8c0a5ad4u, r13);
        return;
    }
    if (r5 == 5u) {
        wr32(0x8c0a5b34u, r13);
        return;
    }
    if (r5 == 6u) {
        wr32(0x8c0d20a4u, r13);
        return;
    }
    if (r5 == 7u) {
        wr32(0x8c0d20a8u, r13);
        return;
    }
    if (r5 < 12u) {
        if ((s32)r13 >= 0 && (s32)r13 < 4) {
            u32 addr = 0x8c0cdc68u + (r5 - 8u) * 20u + r13 * 4u;
            wr32(addr, rd32(addr) + 1u);
        }
        return;
    }
    if ((s32)r13 >= 0 && (s32)r13 < 4) {
        k = r5 - 12u;
        p = 0x8c0a6048u;
        q = 0x8c0cdc68u;
        end = p + 160u;
        wr32(0x8cffdff0u, p);
        if (p < end) {
            do {
                if (rd32(p) == k) {
                    wr32(q + 0x10u, rd32(q + 0x10u) + 1u);
                }
                p += 0x28u;
                q += 0x14u;
            } while (p < end);
        }
    }
}
