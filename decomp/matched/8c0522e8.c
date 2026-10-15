#include "tc_rt.h"

u32 fn_8c0522e8(u32 param_r4)
{
    /* r15 after the prologue: entry 0x8cffe000 minus the 20-byte frame */
    u32 sp = 0x8cffdfec;
    u32 r12 = 0;
    u32 r13 = param_r4;
    u32 cnt;
    u32 p;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 t2;
    u32 t3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    TcArgs a = {{0}, {0}, {0}, {0}};

    a.r[0] = sp;
    if (tc_call(0x8c073c52, &a) != 0) {
        if (r13 == 0) {
            r13 = 0x8c0fc35c;
        }
        cnt = rd32(sp);
        wr32(r13, cnt);
        wr32(r13 + 8, 0xffffffffu);
        a.r[0] = cnt * 0x28;
        p = tc_call(0x8c04f0cc, &a);
        wr32(r13 + 4, p);
        if (p != 0) {
            wr32(r13 + 12, 0xffffffffu);
            r5 = p;
            r6 = rd32(sp + 4);
            r4 = 0;
            if ((s32)rd32(r13) > 0) {
                do {
                    t3 = rd32(r6);
                    r4 += 1;
                    t2 = rd32(r6 + 4);
                    wr32(r5, t3);
                    wr32(r5 + 4, t2);
                    t3 = rd32(r6 + 8);
                    t2 = rd32(r6 + 12);
                    wr32(r5 + 8, t3);
                    wr32(r5 + 12, t2);
                    t3 = rd32(r6 + 16);
                    t2 = rd32(r6 + 20);
                    wr32(r5 + 16, t3);
                    wr32(r5 + 20, t2);
                    t3 = rd32(r6 + 24);
                    r6 += 0x1c;
                    wr32(r5 + 24, t3);
                    r5 += 0x28;
                } while ((s32)r4 < (s32)rd32(r13));
            }

            fr5 = 1.0f;
            fr5 = fr5 + fr5;
            fr4 = 1.0f;
            fr6 = rdf32(0x8c0524b8);
            a.r[0] = r13;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            (void)tc_call(0x8c052568, &a);
            r12 = 1;
        }
        a.r[0] = rd32(sp + 4);
        (void)tc_call(0x8c04f102, &a);
    }
    return r12;
}
