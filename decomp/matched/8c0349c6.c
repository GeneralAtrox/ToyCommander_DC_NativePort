#include "tc_rt.h"

void fn_8c0349c6(s32 param_2, s32 param_3)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 base;
    u32 blk;
    u32 r13;
    f32 s0;
    f32 s2;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    /* 8c0349c6..8c0349e6: per-index block at base + 0x1c0, header zeroed */
    base = 0x8c0d5904u + (u32)param_2 * 620u;
    blk = base + 0x1c0u;
    s0 = rdf32(base + 0x30u);
    wr8(blk, (u8)0);
    wr8(blk + 1u, (u8)0);
    wr16(blk + 2u, (u16)0);
    r13 = blk + 4u;

    /* 8c0349f6..8c0349fe: no-argument calls, r4 still holds param_3 */
    a.r[0] = (u32)param_3;
    (void)tc_callf(0x8c061498u, &a);
    a.r[0] = (u32)param_3;
    (void)tc_call(0x8c0615c0u, &a);

    /* 8c034a04: r4 = r13 + 0x1c */
    a.r[0] = r13 + 0x1cu;
    (void)tc_call(0x8c06141cu, &a);

    /* 8c034a0a..8c034a10: r4 = blk + 0x14, r5 = blk + 0x38, fr4 = s0 */
    a.r[0] = r13 + 0x10u;
    a.r[1] = r13 + 0x34u;
    a.fr[0] = s0;
    (void)tc_call(0x8c033ecc, &a);

    /* 8c034a14..8c034a1c: r4 = blk + 0x14, r5 = param_3 + 0x24 */
    a.r[0] = r13 + 0x10u;
    a.r[1] = (u32)param_3 + 0x24u;
    (void)tc_call(0x8c033ee6u, &a);

    /* 8c034a1e..8c034a2a */
    fr3 = rdf32(0x8c034a70u);
    fr2 = s0;
    fr2 = fr2 * fr3;
    s2 = fr2;

    /* 8c034a2c..8c034a40 */
    fr1 = rdf32(base + 0x28u);
    fr1 = fr1 * fr2;
    wrf32(r13 + 0x40u, fr1);
    fr1 = rdf32(base + 0x2cu);
    fr2 = s2;
    fr1 = fr1 * fr2;
    fr2 = 1.0f;
    wrf32(r13 + 0x44u, fr1);

    /* 8c034a44..8c034a50: tail call, r4 = r13 */
    wrf32(r13 + 0x48u, fr2);
    a.r[0] = r13;
    (void)tc_call(0x8c05ff8cu, &a);
}
