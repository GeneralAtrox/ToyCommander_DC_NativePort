#include "tc_rt.h"

u32 fn_8c073aee(void)
{
    TcArgs args = {0};
    TcArgs args_fv = {0};
    u32 off;
    u32 r0;
    f32 fr_f;
    f32 fr_g;
    s32 ftrc_f;
    s32 ftrc_g;

    /* 8c073af0..8c073afe: if (*0x8c111230 >= *0x8c11122c) *0x8c111230 = 0 */
    if ((s32)rd32(0x8c111230u) >= (s32)rd32(0x8c11122cu)) {
        wr32(0x8c111230u, 0u);
    }

    /* 8c073b02: bsr 0x8c0738e0 (no arguments) */
    (void)tc_call(0x8c0738e0u, &args);

    /* 8c073b06..8c073b12: *0x8c111ee8 = 0; off = *0x8c111230 * 0x68 */
    wr32(0x8c111ee8u, 0u);
    off = rd32(0x8c111230u) * 0x68u;

    /* 8c073b12..8c073b16: r0 = *(u32 *)(0x8c110e80 + off) */
    r0 = rd32(0x8c110e80u + off);

    /* 8c073b18..8c073b1e: if (r0 == 2) bsr 0x8c0739a2 (no arguments) */
    if (r0 == 2u) {
        (void)tc_call(0x8c0739a2u, &args);
    }

    /* 8c073b20..8c073b26: if (*0x8c111eec < 0) { ... } */
    if ((s32)rd32(0x8c111eecu) < 0) {
        /* 8c073b2c..8c073b34: ftrc of *0x8c0fc434 -> r5, ftrc of *0x8c0fc430 -> r4 */
        fr_f = rdf32(0x8c0fc434u);
        ftrc_f = sh4_ftrc(fr_f);
        fr_g = rdf32(0x8c0fc430u);
        ftrc_g = sh4_ftrc(fr_g);

        /* 8c073b36: bsr 0x8c073a56 with r4 = ftrc(G), r5 = ftrc(F) */
        args_fv.r[0] = (u32)ftrc_g;
        args_fv.r[1] = (u32)ftrc_f;
        r0 = tc_call(0x8c073a56u, &args_fv);

        /* 8c073b3a: *0x8c111eec = r0 */
        wr32(0x8c111eecu, r0);
    }

    /* 8c073b3e..8c073b46: return *0x8c111ee8 */
    return rd32(0x8c111ee8u);
}
