#include "tc_rt.h"

void fn_8c01eefa(s32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 sp = 0x8cffe000u;
    u32 r4 = (u32)param_r4;
    u32 iv5;
    u32 p;
    u32 q;
    u32 flag;
    u32 r6;
    u32 t1;

    /* prologue: push r13, r12, PR (the caller's values are not visible to this C code) */
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 0u);
    wr32(sp - 12u, 0u);
    sp -= 24u;

    if (r4 != 0u) {
        if (r4 == 0xffffffffu) {
            r4 = rd32(0x8c0a72bcu);
        }
        iv5 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + ((r4 - 1u) << 2));
        p = rd32(iv5 + 264u);
        q = rd32(rd32(iv5 + 256u));
        if ((s32)q >= 2) {
            if ((s32)q >= 5) {
                flag = rd32(p + 0x30u);
                if ((flag & 1u) != 0u) {
                    wr32(p + 0x30u, flag & 0xfffffffeu);
                    r6 = 1u;
                } else {
                    r6 = 0u;
                }
                wrf32(p + 0x2cu, param_fr6);
                wrf32(p + 0x28u, param_fr5);
                wrf32(p + 0x24u, param_fr4);
                if (r6 != 0u) {
                    t1 = rd32(p + 0x34u);
                    if (t1 != 0u && (rd8(p + 0x30u) & 1u) != 1u) {
                        TcArgs args = {0};
                        f32 f8;
                        f32 f6;
                        f32 f9;
                        f32 f5;
                        f32 f4;
                        f32 f7;

                        args.r[0] = sp;
                        args.r[1] = p;
                        args.r[2] = rd32(p + 0x34u) + 12u;
                        tc_call(0x8c062d38u, &args);

                        f8 = rdf32(sp);
                        f6 = rdf32(p + 0x24u);
                        f9 = rdf32(sp + 4u);
                        f5 = rdf32(p + 0x28u);
                        f4 = rdf32(sp + 8u);
                        f7 = rdf32(p + 0x2cu);
                        f6 = f6 + f8;
                        f5 = f5 + f9;
                        f7 = f7 + f4;
                        wrf32(p + 0x2cu, f7);
                        wrf32(p + 0x28u, f5);
                        wrf32(p + 0x24u, f6);
                        wr32(p + 0x30u, rd32(p + 0x30u) | 1u);
                    }
                }
            } else {
                wrf32(p + 0x2cu, param_fr6);
                wrf32(p + 0x28u, param_fr5);
                wrf32(p + 0x24u, param_fr4);
            }

            wr32(iv5 + 0x68u, rd32(iv5 + 0x68u) | 0x10u);
            if ((rd32(iv5 + 0x64u) & 0x10u) == 0u) {
                TcArgs args2 = {0};

                args2.r[0] = iv5 + 164u;
                tc_call(0x8c04472au, &args2);
            }
        }
    }
}
