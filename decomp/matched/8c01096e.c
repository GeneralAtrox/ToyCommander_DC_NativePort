#include "tc_rt.h"

u32 fn_8c01096e(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    u32 r0;
    u32 frame = 0x8cffdff0u; /* r15 after the prologue: local spill slot at @r15 */
    f32 fr3;
    f32 fr6;
    f32 fr7;
    f32 fr10;
    f32 fr11;

    r0 = tc_call(rd32(0x8c0fc460u), &args);
    if (r0 == 0u) {
        return 0u;
    }

    if (rd32(0x8c0c6be0u) == 0u) {
        return 1u;
    }

    fr3 = rdf32(0x8c0a77a0u);
    wrf32(frame, fr3);
    fr3 = rdf32(0x8c010a2cu);
    wrf32(0x8c0a77a0u, fr3);

    if (rd32(0x8c0c6becu) != 0u) {
        do {
            r0 = tc_call(0x8c04bfe0u, &args);
        } while (r0 != 0u);
        wr32(0x8c0c6becu, 0u);
    }

    fr10 = rdf32(0x8c0c6be8u);
    args.r[0] = rd32(0x8c0c6be0u);
    fr7 = rdf32(0x8c0fc434u);
    fr6 = rdf32(0x8c0fc430u);
    fr11 = rdf32(0x8c0c6be4u);

    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = fr10;
    args.fr[7] = fr11;
    (void)tc_call(0x8c0518c6u, &args);

    fr3 = rdf32(frame);
    wrf32(0x8c0a77a0u, fr3);
    return 1u;
}
