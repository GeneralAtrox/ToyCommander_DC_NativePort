#include "tc_rt.h"

f32 fn_8c03efc4(s32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5)
{
    u32 r13 = (u32)param_r4;
    u32 r12;
    u32 r0;
    f32 fr2;
    f32 fr3;
    f32 slot4 = param_fr4; /* [r15+4] */
    f32 slot0 = param_fr5; /* [r15+0] */
    u32 slot8 = (u32)param_r5; /* [r15+8] */

    if (rd32(r13 + 0x18) != 0) {
        if (rd32(0x8c0a5ac4u) == 0) {
            TcArgs a_738 = { { rd32(r13 + 0x18), rd32(r13 + 0x10), 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
            r0 = tc_call(0x8c039738u, &a_738);
        } else {
            TcArgs a_774 = { { rd32(r13 + 0x18), rd32(r13 + 0x10), 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
            r0 = tc_call(0x8c039774u, &a_774);
        }
        r12 = r0;

        if ((s32)r12 > 0) {
            fr2 = slot0;
            fr3 = rdf32(0x8c03f0c4u);
            fr2 = fr2 - fr3;
            slot0 = fr2;

            if (slot8 != 0) {
                if (rd32(0x8c0a5ac4u) == 0) {
                    fr2 = rdf32(0x8c03f0ccu);
                } else {
                    fr2 = rdf32(0x8c03f0c8u);
                }
                TcArgs a_ef3e = { { rd32(r13 + 0x14), 0u, 0u, 0u }, { slot4 + fr2, slot0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
                (void)tc_call(0x8c03ef3eu, &a_ef3e);
            }

            if (rd32(0x8c0a5ac4u) == 0) {
                fr3 = rdf32(0x8c03f0d4u);
            } else {
                fr3 = rdf32(0x8c03f0d0u);
            }
            fr2 = slot0;
            fr2 = fr2 - fr3;
            slot0 = fr2;

            TcArgs a_e98 = { { r12, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
            r0 = tc_call(0x8c040e98u, &a_e98);

            TcArgs a_912 = { { r0, 0u, 0u, 0u }, { slot4, slot0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
            (void)tc_call(0x8c015912u, &a_912);

            if (rd32(0x8c0a5ac4u) == 0) {
                fr3 = rdf32(0x8c03f0e4u);
            } else {
                fr3 = rdf32(0x8c03f0e0u);
            }
            fr2 = slot4;
            fr2 = fr2 + fr3;
            slot4 = fr2;
        }
    }

    return slot4;
}
