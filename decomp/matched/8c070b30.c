#include "tc_rt.h"

void fn_8c070b30(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 r14 = sh4_r(14);
    u32 r13_entry = sh4_r(13);
    u32 r6;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8;
    f32 prod;
    TcArgs args;

    /* mov.l r13,@-r15  (slot 0x8cffdffc) */
    wr32(0x8cffdffcu, r13_entry);
    /* sts.l PR,@-r15   (slot 0x8cffdff8): PR is not readable here, not stored */
    /* mov.l r7,@(4,r15) with r15 = 0x8cffdff0 */
    wr32(0x8cffdff4u, param_3);

    fr3 = rdf32(param_2);
    fr4 = rdf32(param_1);
    fr4 = fr4 - fr3;
    fr3 = 1e-6f;
    fr5 = rdf32(0x8c0fd600u);
    fr6 = rdf32(0x8c0fd5fcu);
    fr2 = fr4;
    if (fr2 < 0.0f) {
        fr2 = -fr2;
    }
    r6 = r14;
    if (fr2 > fr3) {
        fr2 = rdf32(param_1);
        fr1 = fr4;
        fr2 = fr2 - fr6;
        fr4 = fr2;
        fr4 = fr4 / fr1;
    } else {
        fr4 = 1.0f;
    }

    /* fr4 = t */
    wrf32(r6, fr6);
    wrf32(r6 + 12u, fr5);
    fr3 = rdf32(param_2 + 4u);
    fr6 = rdf32(param_2);
    fr7 = rdf32(param_1 + 4u);
    fr3 = fr3 * fr6;
    fr0 = fr4;
    fr2 = rdf32(param_1 + 8u);
    fr8 = fr3;
    fr8 = fr8 - fr7;
    fr3 = rdf32(param_2 + 8u);
    fr3 = fr3 * fr6;
    prod = fr0 * fr8;
    fr7 = fr7 + prod;
    fr6 = fr3;
    fr6 = fr6 - fr2;
    fr3 = fr7;
    fr3 = fr3 * fr5;
    wrf32(r6 + 4u, fr3);
    fr3 = rdf32(param_1 + 8u);
    prod = fr0 * fr6;
    fr3 = fr3 + prod;
    fr3 = fr3 * fr5;
    wrf32(r6 + 8u, fr3);
    wrf32(0x8cffdff0u, fr4);

    {
        args.r[0] = r14;
        args.r[1] = param_r5;
        args.r[2] = param_3;
        args.r[3] = param_2;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        args.fr[4] = fr8;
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
        (void)tc_call(0x8c074e08u, &args);
    }

    /* store-queue model: the 32-byte slot pref @(r14+0x10) sends keeps the
       bytes the queue held from the slot sent 0x40 bytes earlier; only the
       words stored below overwrite it. Only when r14 is in the SQ window. */
    if ((r14 & 0xfc000000u) == 0xe0000000u) {
        u32 sq_s = r14 + 16u;
        u32 sq_i;
        for (sq_i = 0u; sq_i < 16u; sq_i += 4u) {
            wr32(sq_s + sq_i, rd32(sq_s - 0x40u + sq_i));
        }
    }

    wr32(r14, 0xe0000000u);
    fr3 = rdf32(0x8c0fc3b0u);
    wrf32(r14 + 16u, fr3);
    sh4_set_r(14, r14 + 32u);
}
