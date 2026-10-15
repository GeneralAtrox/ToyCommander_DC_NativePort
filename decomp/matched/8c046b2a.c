#include "tc_rt.h"

u32 fn_8c046b2a(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 7 words and does add #-0x38,r15 (0x54 bytes) */
    u32 sp = 0x8cffe000u - 0x54u;
    u32 a = (u32)param_r4;
    u32 b = (u32)param_r5;
    u32 c = (u32)param_r6;
    u32 d = param_r7;
    u32 r8;
    u32 r9 = 0;
    u32 p;
    u32 q;
    u32 x2;
    u32 x5;
    u32 idx;
    u32 cur;
    u32 obj;
    u32 tbl_flags;
    u32 v108;
    f32 fr3;
    f32 fr4;
    TcArgs args_ff5 = {0};
    TcArgs args_365e = {0};

    wr32(sp + 0xc, a);
    wr32(sp + 0x8, b);
    wr32(sp + 0x4, c);
    fr3 = rdf32(d + 0x20);
    r8 = rd32(d);
    wrf32(sp, fr3);

    p = rd32(0x8c0c78a0u);
    q = rd32(p + 0xcc);
    x2 = rd32(q + 0x40);
    x5 = rd32(q + 0x3c);
    idx = a + x5 * x2 * c + x5 * b;
    /* bucket address is q+0xac + idx*12; the first load gives the list head */
    cur = rd32(q + 0xac + idx * 12u);

    while (cur != 0) {
        if (rd32(cur + 8) == 1) {
            obj = rd32(cur + 4);
            if (rd32(obj + 0x6c) != rd32(q)) {
                /* the delay slot of bt/s stores here whenever this path is taken */
                wr32(obj + 0x6c, rd32(q));
                if (r8 != obj) {
                    tbl_flags = rd32(obj + 0x64);
                    if ((tbl_flags & 2) == 0 && (tbl_flags & 4) != 0) {
                        v108 = rd32(obj + 0x108);
                        wr32(sp + 0x10, v108);
                        args_ff5.r[0] = v108;
                        args_ff5.r[1] = sp + 0x2c;
                        args_ff5.r[2] = d + 4;
                        args_ff5.r[3] = d + 0x10;
                        fr4 = tc_callf(0x8c05ff2c, &args_ff5);
                        if (rdf32(sp) > fr4) {
                            r9 = obj;
                            wrf32(sp, fr4);
                            wr32(sp + 0x20, rd32(sp + 0x2c));
                            wr32(sp + 0x24, rd32(sp + 0x30));
                            wr32(sp + 0x28, rd32(sp + 0x34));
                        }
                    }
                }
            }
        }
        cur = rd32(cur);
    }

    if (r9 != 0 && rdf32(d + 0x20) > rdf32(sp)) {
        wr32(d + 0x24, rd32(sp + 0x20));
        wr32(d + 0x28, rd32(sp + 0x24));
        wr32(d + 0x2c, rd32(sp + 0x28));
        wrf32(d + 0x20, rdf32(sp));
        wr32(d + 0x30, r9);
    }

    if (rd32(d + 0x30) != 0) {
        args_365e.r[0] = sp + 0x14;
        args_365e.r[1] = d + 0x24;
        (void)tc_call(0x8c04365e, &args_365e);
        if (rd32(sp + 0x14) == rd32(sp + 0xc) &&
            rd32(sp + 0x18) == rd32(sp + 0x8) &&
            rd32(sp + 0x1c) == rd32(sp + 0x4)) {
            return 0;
        }
    }
    return 1;
}
