#include "tc_rt.h"

u32 fn_8c07acd8(u32 param_1)
{
    u32 node;
    u32 v;
    u32 skip;
    f32 fr2;
    f32 fr3;

    if ((rd32(param_1 + 0x5cu) & 0x400u) == 0u) {
        node = rd32(param_1);
        while (node != 0u) {
            skip = 0u;
            if ((rd32(node + 0x60u) & 4u) == 0u) {
                skip = 1u;
            }
            if (skip == 0u) {
                fr2 = rdf32(node + 0x3cu);
                fr3 = rdf32(param_1 + 0x3cu);
                if (fr2 > fr3) {
                    skip = 1u;
                }
            }
            if (skip == 0u) {
                fr2 = rdf32(node + 0x44u);
                fr3 = rdf32(param_1 + 0x44u);
                if (fr3 > fr2) {
                    skip = 1u;
                }
            }
            if (skip == 0u) {
                fr2 = rdf32(node + 0x40u);
                fr3 = rdf32(param_1 + 0x40u);
                if (fr2 > fr3) {
                    skip = 1u;
                }
            }
            if (skip == 0u) {
                fr2 = rdf32(node + 0x48u);
                fr3 = rdf32(param_1 + 0x48u);
                if (fr3 > fr2) {
                    skip = 1u;
                }
            }
            if (skip == 0u) {
                v = rd32(param_1 + 0x60u);
                wr32(param_1 + 0x60u, v & 0xfffffffbu);
                return 0u;
            }
            node = rd32(node);
        }
        v = rd32(param_1 + 0x60u);
        wr32(param_1 + 0x60u, v | 4u);
        return 1u;
    }
    v = rd32(param_1 + 0x60u);
    wr32(param_1 + 0x60u, v & 0xfffffffbu);
    return 0u;
}
