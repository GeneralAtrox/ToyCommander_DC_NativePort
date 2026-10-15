#include "tc_rt.h"

void fn_8c075ec8(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 f = 0x8cffe000u - 564u; /* frame: r15 after the prologue */
    u32 r11 = p + 256u;
    u32 x = 0u;
    u32 r10 = 0u;
    u32 p5 = 0u;

    wr32(f, rd32(p + 512u));
    if (rd8(p + 256u) != 0) {
        TcArgs a1 = {0};
        a1.r[0] = r11;
        a1.r[1] = f + 280u;
        r11 = tc_call(0x8c04cb24u, &a1);
    } else {
        wr32(f + 280u, rd32(0x8c0a2770u));
    }
    wr32(p + 524u, 0u);

    while (r11 != 0u) {
        {
            TcArgs a2 = {0};
            a2.r[0] = f + 280u;
            a2.r[1] = f + 4u;
            if (rd32(0x8c0a758cu) != 0u) {
                x = tc_call(0x8c04de22u, &a2);
            } else {
                x = tc_call(0x8c04d2c4u, &a2);
            }
        }
        if (x != 0xffffffffu) {
            r10 = 0u;
            do {
                if ((rd32(f + 4u) & 0x10u) == 0u) {
                    if ((rd32(p + 540u) & 0x40u) != 0u) {
                        TcArgs a3 = {0};
                        a3.r[0] = f + 24u;
                        p5 = tc_call(0x8c04ca24u, &a3);
                    } else {
                        p5 = f + 24u;
                    }
                    {
                        TcArgs a4 = {0};
                        a4.r[0] = p;
                        a4.r[1] = p5;
                        a4.r[2] = rd32(p + 536u);
                        tc_call(0x8c075942u, &a4);
                    }
                    wr32(p + 524u, rd32(p + 524u) + 1u);
                }
                {
                    TcArgs a5 = {0};
                    a5.r[0] = x;
                    a5.r[1] = f + 4u;
                    if (rd32(0x8c0a758cu) == 0u) {
                        r10 = tc_call(0x8c04d30eu, &a5);
                    } else {
                        r10 = tc_call(0x8c04de9cu, &a5);
                    }
                }
            } while (r10 == 0u);
            {
                TcArgs a6 = {0};
                a6.r[0] = x;
                if (rd32(0x8c0a758cu) == 0u) {
                    tc_call(0x8c06ef32u, &a6);
                } else {
                    tc_call(0x8c04dec6u, &a6);
                }
            }
        }
        {
            TcArgs a7 = {0};
            a7.r[0] = r11;
            a7.r[1] = f + 280u;
            r11 = tc_call(0x8c04cb24u, &a7);
        }
    }

    if ((rd32(p + 540u) & 0x10u) != 0u && (s32)rd32(p + 524u) > 1) {
        wr32(0x8c1128b0u, rd32(p + 564u));
        {
            u32 sum = rd32(p + 576u) + rd32(f) * rd32(p + 580u);
            TcArgs a8 = {0};
            a8.r[0] = sum;
            a8.r[1] = rd32(p + 524u);
            a8.r[2] = 4u;
            a8.r[3] = 0x8c075928u;
            tc_call(0x8c094960u, &a8);
        }
    }
}
