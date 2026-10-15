#include "tc_rt.h"

u32 fn_8c017248(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7)
{
    /* r15 is 0x8cffe000 at entry; the frame (0x38 bytes of locals) sits just below it. */
    u32 fp = 0x8cffe000u - 0x54u;
    u32 p = param_r7;
    u32 r9 = 0;
    u32 x;
    u32 y;
    u32 z1;
    u32 z2;
    u32 z3;
    u32 z4;
    u32 n;
    u32 cur;
    u32 t;
    f32 ret;
    TcArgs args = {0};

    wr32(fp + 0x0cu, (u32)param_r4);
    wr32(fp + 0x08u, (u32)param_r5);
    wr32(fp + 0x04u, (u32)param_r6);
    wr32(fp + 0x10u, rd32(p));
    wrf32(fp, rdf32(p + 0x20u));

    x = rd32(0x8c0c78a0u);
    y = rd32(x + 0xccu);

    /* list head slot = (A + B*Y3c + Y3c*(Y40*C)) * 12 + Y + 0xac */
    z1 = rd32(y + 0x40u) * rd32(fp + 0x04u);
    z2 = rd32(y + 0x3cu) * z1;
    z3 = z2 + rd32(y + 0x3cu) * rd32(fp + 0x08u);
    z4 = z3 + rd32(fp + 0x0cu);
    n = z4 * 12u + y + 0xacu;

    cur = rd32(n);
    while (cur != 0u) {
        if (rd32(cur + 0x08u) == 1u) {
            t = rd32(cur + 0x04u);
            if (t != rd32(rd32(fp + 0x10u) + 0x1bcu)) {
                if (rd32(t + 0x6cu) != rd32(y)) {
                    u32 flags = rd32(t + 0x64u);
                    if ((flags & 0x2u) == 0u && (flags & 0x4u) != 0u) {
                        wr32(t + 0x6cu, rd32(y));
                        args.r[0] = rd32(t + 0x108u);
                        args.r[1] = fp + 0x2cu;
                        args.r[2] = p + 0x04u;
                        args.r[3] = p + 0x10u;
                        ret = tc_callf(0x8c05ff2cu, &args);
                        if (rdf32(fp) > ret) {
                            wrf32(fp, ret);
                            wr32(fp + 0x20u, rd32(fp + 0x2cu));
                            wr32(fp + 0x24u, rd32(fp + 0x30u));
                            wr32(fp + 0x28u, rd32(fp + 0x34u));
                            r9 = t;
                        }
                    }
                }
            }
        }
        cur = rd32(cur);
    }

    if (r9 != 0u) {
        if (rdf32(p + 0x20u) > rdf32(fp)) {
            wr32(p + 0x30u, r9);
            wrf32(p + 0x20u, rdf32(fp));
            wr32(p + 0x24u, rd32(fp + 0x20u));
            wr32(p + 0x28u, rd32(fp + 0x24u));
            wr32(p + 0x2cu, rd32(fp + 0x28u));
        }
    }

    if (rd32(p + 0x30u) == 0u) {
        return 1u;
    }

    args.r[0] = fp + 0x14u;
    args.r[1] = p + 0x24u;
    tc_call(0x8c04365eu, &args);

    if (rd32(fp + 0x14u) != rd32(fp + 0x0cu)) {
        return 1u;
    }
    if (rd32(fp + 0x18u) != rd32(fp + 0x08u)) {
        return 1u;
    }
    if (rd32(fp + 0x1cu) != rd32(fp + 0x04u)) {
        return 1u;
    }
    return 0u;
}
