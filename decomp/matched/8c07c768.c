#include "tc_rt.h"

u32 fn_8c07c768(u32 param_2, s32 param_3, s32 param_4)
{
    u32 r13;
    u32 sp;
    u32 r2;
    u32 r3;
    u32 r4;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    r13 = param_2;
    sp = 0x8cffdff0u;
    wr32(sp + 0u, (u32)param_3);
    wr32(sp + 4u, (u32)param_4);

    if (r13 == 0u) {
        return 0u;
    }

    r2 = rd32(r13);
    if (r2 != 0u) {
        r4 = fn_8c07c768(rd32(r13), (s32)rd32(sp + 0u), (s32)rd32(sp + 4u));
        if (r4 != 0u) {
            return r4;
        }
    }

    /* LAB_8c07c798 */
    r2 = rd32(r13 + 0x5cu);
    if ((r2 & 0x400u) != 0u) {
        return 0u;
    }

    /* LAB_8c07c7a2 */
    r2 = rd32(sp + 0u);
    fr2 = rdf32(r13 + 0x3cu);
    fr3 = (f32)(s32)r2;
    fr4 = fr3;
    if (fr2 > fr3) {
        return 0u;
    }

    /* LAB_8c07c7b2 */
    fr3 = rdf32(r13 + 0x44u);
    if (fr4 > fr3) {
        return 0u;
    }

    /* LAB_8c07c7ba */
    r3 = rd32(sp + 4u);
    fr2 = rdf32(r13 + 0x40u);
    fr3 = (f32)(s32)r3;
    fr4 = fr3;
    if (fr2 > fr3) {
        return 0u;
    }

    /* LAB_8c07c7ca */
    fr3 = rdf32(r13 + 0x48u);
    if (fr4 > fr3) {
        return 0u;
    }

    /* LAB_8c07c7d2 */
    return r13;
}
