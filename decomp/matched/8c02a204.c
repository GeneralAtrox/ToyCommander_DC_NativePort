#include "tc_rt.h"

void fn_8c02a204(void)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 16u; /* r15 after sts.l PR,@-r15 and add #-0xc,r15 */
    u32 iVar5;
    u32 r2;
    u32 r3;
    u32 v;
    u32 i;
    u32 p;
    u32 q;

    iVar5 = rd32(0x8c0cabacu);
    wr32(sp + 8u, iVar5);
    if (iVar5 == 0u) {
        return;
    }

    if (rd32(0x8c0a60f0u) != 0u && (rd32(0x8c0a76c4u) & 0x200u) != 0u) {
        wr32(sp - 8u, 0xff11429eu);
        wr32(sp - 4u, 1u);
        args.r[0] = rd32(0x8c0d3da4u);
        args.r[1] = 0u;
        args.r[2] = 1u;
        args.r[3] = 0xffffffffu;
        args.fr[0] = rdf32(0x8c02a2acu);
        args.fr[1] = rdf32(0x8c02a2a4u);
        args.fr[2] = rdf32(0x8c02a2a0u);
        args.fr[3] = rdf32(0x8c02a29cu);
        args.s[0] = 0xff11429eu;
        args.s[1] = 1u;
        tc_call(0x8c02872cu, &args);
    }

    /* LAB_8c02a252 */
    r2 = rd32(0x8c0a5a78u);
    r3 = rd32(0x8c0a6044u);
    if (r2 != r3) {
        if ((s32)r3 >= 0) {
            if (r2 == r3 + 1u) {
                wr32(0x8c0a6108u, rd32(0x8c0a6108u) - 0x2492u);
            } else if (rd32(0x8c0a6044u) == 6u && rd32(0x8c0a5a78u) == 0u) {
                wr32(0x8c0a6108u, rd32(0x8c0a6108u) - 0x2492u);
            } else {
                wr32(0x8c0a6108u, rd32(0x8c0a6108u) + 0x2492u);
            }
            wrf32(0x8c0a6100u, rdf32(0x8c02a388u));
        }
        /* LAB_8c02a2d2 */
        wr32(0x8c0a6044u, rd32(0x8c0a5a78u));
        args.r[0] = iVar5;
        args.r[1] = 0x8c0d2328u;
        args.r[2] = rd32(0x8c0a5ab4u);
        args.r[3] = rd32(0x8c0a76c4u);
        tc_call(0x8c0286f8u, &args);
    }

    /* LAB_8c02a2ea */
    p = rd32(0x8c0cabb0u);
    wr32(p + 0x38u, 0x8c0d2328u);
    q = rd32(0x8c0cabb4u);
    wr32(q + 0x38u, 0x8c0d2328u);
    wr32(rd32(0x8c0cabb8u) + 0x38u, 0x8c0d2328u);
    wr32(rd32(0x8c0cabbcu) + 0x38u, 0x8c0d2328u);

    args.r[0] = iVar5;
    args.r[1] = rd32(0x8c0a76c4u);
    tc_call(0x8c05078cu, &args);

    wr32(sp - 4u, 0xfa0u);
    args.r[0] = 0x28u;
    args.r[1] = 0x50u;
    args.r[2] = 0x190u;
    args.r[3] = 0x190u;
    args.s[0] = 0xfa0u;
    tc_call(0x8c0299a4u, &args);

    args.r[0] = iVar5 + 0x24u;
    args.r[1] = 0xfa0u;
    args.r[2] = 0x8000u;
    args.r[3] = 0u;
    args.fr[0] = rdf32(0x8c02a3b4u);
    tc_call(0x8c061180u, &args);

    args.r[0] = 0x5555u;
    tc_call(0x8c028e94u, &args);

    /* for (i = 1; i < 8; i++) */
    i = 1u;
    wr32(sp + 4u, i);
    while (i < 8u) {
        args.r[0] = rd32(0x8c0a5abcu);
        args.r[1] = i;
        v = tc_call(0x8c029f4eu, &args);
        wr32(sp, v);
        if ((s32)v > 1) {
            args.r[0] = rd32(0x8c0a5abcu);
            args.r[1] = i;
            if (i < 7u) {
                args.r[2] = rd32(0x8c0cabb0u);
            } else {
                args.r[2] = rd32(0x8c0cabbcu);
            }
            args.r[3] = v;
            tc_call(0x8c029b68u, &args);
        } else {
            args.r[0] = rd32(0x8c0a5abcu);
            args.r[1] = i;
            if (i < 7u) {
                args.r[2] = iVar5;
            } else {
                args.r[2] = rd32(0x8c0cabb8u);
            }
            args.r[3] = v;
            tc_call(0x8c029b68u, &args);
        }
        i = i + 1u;
        wr32(sp + 4u, i);
    }

    /* LAB_8c02a3e8 */
    args.r[0] = 0x2aaau;
    tc_call(0x8c028e94u, &args);

    args.r[0] = rd32(0x8c0a5abcu);
    args.r[1] = rd32(0x8c0a5a78u) + 1u;
    v = tc_call(0x8c029f4eu, &args);
    wr32(sp, v);
    if (v != 0u) {
        /* LAB_8c02a402 */
        r3 = rd32(0x8c0a5abcu);
        r2 = rd32(0x8c0a5a78u);
        args.r[0] = (r3 << 3u) + r2;
        tc_call(0x8c029a04u, &args);
    }
}
