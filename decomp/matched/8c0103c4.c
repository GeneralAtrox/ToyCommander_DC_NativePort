#include "tc_rt.h"

void fn_8c0103c4(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 frame = 0x8cffdfc0u; /* r15 after the prologue: 0x8cffe000 at entry, minus 0x40 */
    u32 sp = frame;
    u32 obj = rd32(0x8c0c6ba0u);
    u32 x;
    u32 base;
    u32 limit;
    u32 entry;
    u32 y;
    u32 ret;
    u32 i;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;

    wr32(frame + 4u, param_2);
    wr32(frame, param_3);

    if (param_1 == 200) {
        x = rd32(obj + 0x108u);
        base = rd32(x + 0x34u);
        limit = rd32(base + 0x40u);
        entry = 0u;
        if (param_3 < limit) {
            entry = rd32(x + 0x44u) + param_3 * 0x30u;
        }
        if (entry != 0u) {
            wr32(frame + 0x8u, rd32(entry));
            wr32(frame + 0xcu, rd32(entry + 0x4u));
            wr32(frame + 0x10u, rd32(entry + 0x8u));
            wr32(frame + 0x14u, rd32(entry + 0xcu));
            wr32(frame + 0x18u, rd32(entry + 0x10u));
            wr32(frame + 0x1cu, rd32(entry + 0x14u));
            wr32(frame + 0x20u, rd32(entry + 0x18u));
            wr32(frame + 0x24u, rd32(entry + 0x1cu));
            wr32(frame + 0x28u, rd32(entry + 0x20u));

            f9 = rdf32(entry + 0x24u);
            f6 = rdf32(x + 0x24u);
            f8 = rdf32(entry + 0x28u);
            f7 = rdf32(x + 0x28u);
            f5 = rdf32(entry + 0x2cu);
            f4 = rdf32(x + 0x2cu);
            f9 = f9 + f6;
            f8 = f8 + f7;
            f5 = f5 + f4;
            wrf32(frame + 0x34u, f5);
            wrf32(frame + 0x30u, f8);
            wrf32(frame + 0x2cu, f9);

            /* pushes: 0x8c011502, 0, param_3, x, frame+8, 0 */
            sp -= 4u;
            wr32(sp, 0x8c011502u);
            sp -= 4u;
            wr32(sp, 0u);
            y = rd32(sp + 0x8u);
            sp -= 4u;
            wr32(sp, y);
            sp -= 4u;
            wr32(sp, x);
            sp -= 4u;
            wr32(sp, frame + 0x8u);
            sp -= 4u;
            wr32(sp, 0u);

            args.r[0] = rd32(sp + 0x1cu);
            args.r[1] = frame + 0x30u;
            args.r[2] = frame + 0x8u;
            args.r[3] = x;
            for (i = 0u; i < 8u; i++) {
                args.s[i] = rd32(sp + 4u * i);
            }
            args.fr[0] = f4;
            args.fr[1] = f5;
            args.fr[2] = f6;
            args.fr[3] = f7;
            args.fr[4] = f8;
            args.fr[5] = f9;
            ret = tc_call(0x8c040f5a, &args);

            args.r[1] = rd32(sp);
            sp += 4u;
            args.r[0] = ret;
            args.r[2] = rd32(sp);
            sp += 4u;
            args.r[3] = rd32(sp);
            sp += 4u;
            for (i = 0u; i < 8u; i++) {
                args.s[i] = rd32(sp + 4u * i);
            }
            (void)tc_call(0x8c065df6, &args);
            sp += 0xcu;
        }
    } else if (param_1 == 202) {
        y = rd32(obj + 0x108u);
        wr32(frame, y);
        args.r[0] = obj;
        args.r[1] = rd32(frame + 0x4u);
        args.r[2] = y + 0x24u;
        for (i = 0u; i < 8u; i++) {
            args.s[i] = rd32(frame + 4u * i);
        }
        (void)tc_call(0x8c041cfe, &args);
    }
}
