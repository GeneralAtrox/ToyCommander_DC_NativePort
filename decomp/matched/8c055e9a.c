#include "tc_rt.h"

void fn_8c055e9a(u32 param_r4, f32 param_fr4, f32 param_fr5)
{
    /* r15 after the prologue (0x8cffe000 - 7*4 - 0x70). Frame locals are guest memory at r15 + disp.
     * The saved r8..r13 and PR slots are not written: their values belong to the caller. */
    u32 r15 = 0x8cffdf74u;
    u32 r4, r9, r12, r13, p, P, bu, idx, tb;
    f32 fr0, fr1, fr2, fr3, fr4, c1, c2;
    TcArgs args = {0};

    wrf32(r15 + 0x54u, param_fr4);
    wrf32(r15 + 0x50u, param_fr5);
    wr32(r15 + 0x0cu, param_r4);

    fr4 = rdf32(0x8c110e04u);
    fr3 = rdf32(r15 + 0x54u);
    if (fr3 > fr4) {
        return;
    }
    fr2 = rdf32(0x8c110e08u);
    fr1 = rdf32(r15 + 0x50u);
    if (fr1 > fr2) {
        return;
    }

    if (rd32(0x8c0a7848u) != 0xffffffffu) {
        args.r[0] = rd32(r15 + 0x0cu);
        args.fr[0] = rdf32(r15 + 0x54u);
        args.fr[1] = rdf32(r15 + 0x50u);
        tc_call(0x8c055790u, &args);
        return;
    }

    /* LAB_8c055f00 */
    if (rd32(r15 + 0x0cu) == 0u) {
        return;
    }
    if (rd8(rd32(r15 + 0x0cu)) == 0u) {
        return;
    }
    P = rd32(0x8c0a783cu);
    if (rd32(P) == 0u) {
        return;
    }

    /* LAB_8c055f24 */
    r13 = rd32(0x8c0a7844u);
    wrf32(r15 + 0x4cu, fr4);
    if (rd32(0x8c0a7840u) != 0u) {
        fr2 = rdf32(r15 + 0x4cu);
        fr3 = rdf32(0x8c0fcdf8u);
        fr2 = fr2 + fr3;
        wrf32(r15 + 0x4cu, fr2);
    }

    /* LAB_8c055f42 */
    P = rd32(0x8c0a783cu);
    args.r[0] = P + 4u;
    tc_call(0x8c0553fcu, &args);

    c1 = rdf32(0x8c056060u);
    fr3 = c1;
    fr2 = rdf32(r15 + 0x54u);
    if (fr2 == fr3) {
        /* LAB_8c055f58 */
        c2 = rdf32(0x8c056064u);
        fr1 = c2;
        fr0 = rdf32(0x8c0fc430u);
        fr0 = fr0 * fr1;
        r15 = r15 - 4u;
        wrf32(r15, fr0);
        args.r[0] = rd32(r15 + 0x10u);
        args.s[0] = rd32(r15);
        fr0 = tc_callf(0x8c056224u, &args);
        fr2 = rdf32(r15);
        r15 = r15 + 4u;
        fr3 = c2;
        fr0 = fr0 * fr3;
        fr2 = fr2 - fr0;
        wrf32(r15 + 0x54u, fr2);
    }

    /* LAB_8c055f76 */
    c1 = rdf32(0x8c056060u);
    fr3 = c1;
    fr2 = rdf32(r15 + 0x50u);
    if (fr2 == fr3) {
        /* LAB_8c055f82 */
        fr1 = rdf32(0x8c056064u);
        fr3 = rdf32(0x8c0fcdfcu);
        fr0 = rdf32(0x8c0fc434u);
        fr3 = fr3 * fr1;
        fr0 = fr0 * fr1;
        fr0 = fr0 - fr3;
        wrf32(r15 + 0x50u, fr0);
    }

    /* LAB_8c055f98 */
    fr3 = rdf32(0x8c056064u);
    fr4 = rdf32(r15 + 0x54u) + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(r15 + 0x1cu, fr0);
    fr3 = rdf32(0x8c056064u);
    fr4 = rdf32(r15 + 0x50u) + fr3;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c068140u, &args);
    wrf32(r15 + 0x20u, fr0);

    /* LAB_8c055fbe */
    P = rd32(0x8c0a783cu);
    fr3 = rdf32(P + 0x820u);
    fr0 = fr0 + fr3;
    wrf32(r15, fr0);
    P = rd32(0x8c0a783cu);
    fr3 = rdf32(P + 0x81cu);
    fr2 = rdf32(r15 + 0x1cu);
    fr2 = fr2 + fr3;
    wrf32(r15 + 0x10u, fr2);
    if (rd8(rd32(r15 + 0x0cu)) == 0u) {
        return;
    }
    fr3 = rdf32(r15 + 0x4cu);
    if (fr2 > fr3) {
        return;
    }

    r12 = 0xff000000u;
    r9 = 0xe0000000u;
    for (;;) {
        /* LAB_8c055ff6 */
        p = rd32(r15 + 0x0cu) + 1u;
        wr32(r15 + 0x0cu, p);
        bu = rd8(p - 1u);
        if (bu > 32u) {
            /* LAB_8c05600c */
            idx = (bu - 32u) & 0xffu;
            P = rd32(0x8c0a783cu);
            tb = P + 0x14u + idx * 8u;
            fr3 = rdf32(tb);
            wrf32(r15 + 0x08u, fr3);
            fr3 = rdf32(tb + 0x04u);
            wrf32(r15 + 0x04u, fr3);
            P = rd32(0x8c0a783cu);
            fr3 = rdf32(P + 0x814u);
            fr2 = rdf32(r15 + 0x08u);
            fr2 = fr2 + fr3;
            wrf32(r15 + 0x14u, fr2);
            P = rd32(0x8c0a783cu);
            fr3 = rdf32(P + 0x818u);

            /* LAB_8c056088 */
            fr2 = rdf32(r15 + 0x04u);
            fr2 = fr2 + fr3;
            wrf32(r15 + 0x18u, fr2);
            r4 = r15 + 0x60u;
            fr3 = rdf32(0x8c0a77a4u);
            wrf32(r15 + 0x2cu, fr3);
            fr3 = rdf32(r15 + 0x20u);
            wrf32(r15 + 0x44u, fr3);
            fr3 = rdf32(r15 + 0x1cu);
            wrf32(r15 + 0x30u, fr3);
            fr3 = 0.0f;
            wrf32(r4, fr3);
            fr2 = rdf32(r15 + 0x30u);
            wrf32(r4 + 0x04u, fr2);
            fr3 = rdf32(r15 + 0x44u);
            wrf32(r4 + 0x08u, fr3);
            fr3 = rdf32(r15 + 0x2cu);
            wrf32(r4 + 0x0cu, fr3);
            fr3 = rdf32(r15 + 0x08u);
            wrf32(r15 + 0x58u, fr3);
            fr3 = rdf32(r15 + 0x04u);
            wrf32(r15 + 0x5cu, fr3);

            /* call A */
            r15 = r15 - 4u;
            wr32(r15, r9);
            args.r[0] = r15 + 0x64u;
            args.r[1] = r15 + 0x5cu;
            args.r[2] = r13;
            args.r[3] = r12;
            args.s[0] = rd32(r15);
            tc_call(0x8c0583a6u, &args);

            fr3 = rdf32(0x8c0a77a4u);
            r4 = r15 + 0x64u;
            wrf32(r15 + 0x3cu, fr3);
            fr3 = rdf32(r15 + 0x24u);
            wrf32(r15 + 0x40u, fr3);
            fr3 = rdf32(r15 + 0x14u);
            wrf32(r15 + 0x44u, fr3);
            fr3 = 0.0f;
            wrf32(r4, fr3);
            fr2 = rdf32(r15 + 0x44u);
            wrf32(r4 + 0x04u, fr2);
            fr3 = rdf32(r15 + 0x40u);
            wrf32(r4 + 0x08u, fr3);
            fr3 = rdf32(r15 + 0x3cu);
            wrf32(r4 + 0x0cu, fr3);
            fr3 = rdf32(r15 + 0x18u);
            wrf32(r15 + 0x5cu, fr3);
            fr3 = rdf32(r15 + 0x08u);
            wrf32(r15 + 0x60u, fr3);

            /* call B */
            r15 = r15 - 4u;
            wr32(r15, r9);
            args.r[0] = r15 + 0x68u;
            args.r[1] = r15 + 0x60u;
            args.r[2] = r13;
            args.r[3] = r12;
            args.s[0] = rd32(r15);
            tc_call(0x8c0583a6u, &args);

            fr3 = rdf32(0x8c0a77a4u);
            r4 = r15 + 0x68u;
            wrf32(r15 + 0x30u, fr3);
            fr3 = rdf32(r15 + 0x24u);
            wrf32(r15 + 0x2cu, fr3);
            fr3 = 0.0f;
            wrf32(r4, fr3);
            fr2 = rdf32(r15 + 0x2cu);
            wrf32(r4 + 0x04u, fr2);
            fr3 = rdf32(r15 + 0x08u);
            wrf32(r4 + 0x08u, fr3);
            fr3 = rdf32(r15 + 0x30u);
            wrf32(r4 + 0x0cu, fr3);
            fr3 = rdf32(r15 + 0x10u);
            wrf32(r15 + 0x60u, fr3);
            fr3 = rdf32(r15 + 0x20u);
            wrf32(r15 + 0x64u, fr3);

            /* call C */
            r15 = r15 - 4u;
            wr32(r15, r9);
            args.r[0] = r15 + 0x6cu;
            args.r[1] = r15 + 0x64u;
            args.r[2] = r13;
            args.r[3] = r12;
            args.s[0] = rd32(r15);
            tc_call(0x8c0583a6u, &args);

            fr3 = rdf32(0x8c0a77a4u);
            r4 = r15 + 0x6cu;
            wrf32(r15 + 0x54u, fr3);
            fr3 = rdf32(r15 + 0x1cu);
            wrf32(r15 + 0x40u, fr3);
            fr3 = 0.0f;
            wrf32(r4, fr3);
            fr2 = rdf32(r15 + 0x40u);
            wrf32(r4 + 0x04u, fr2);
            fr3 = rdf32(r15 + 0x0cu);
            wrf32(r4 + 0x08u, fr3);
            fr3 = rdf32(r15 + 0x54u);
            wrf32(r4 + 0x0cu, fr3);
            fr3 = rdf32(r15 + 0x20u);
            wrf32(r15 + 0x64u, fr3);
            fr3 = rdf32(r15 + 0x24u);
            wrf32(r15 + 0x68u, fr3);

            /* call D */
            r15 = r15 - 4u;
            wr32(r15, 0xf0000000u);
            args.r[0] = r15 + 0x70u;
            args.r[1] = r15 + 0x68u;
            args.r[2] = r13;
            args.r[3] = r12;
            args.s[0] = rd32(r15);
            tc_call(0x8c0583a6u, &args);
            r15 = r15 + 0x10u;
        }

        /* LAB_8c0561de */
        P = rd32(0x8c0a783cu);
        fr4 = rdf32(P + 0x81cu);
        fr3 = rdf32(r15 + 0x1cu);
        fr3 = fr3 + fr4;
        wrf32(r15 + 0x1cu, fr3);
        fr2 = rdf32(r15 + 0x10u);
        fr2 = fr2 + fr4;
        wrf32(r15 + 0x10u, fr2);
        if (rd8(rd32(r15 + 0x0cu)) == 0u) {
            return;
        }
        fr1 = rdf32(r15 + 0x4cu);
        if (fr2 > fr1) {
            return;
        }
    }
}
