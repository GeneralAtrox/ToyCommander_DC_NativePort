#include "tc_rt.h"

void fn_8c039b5c(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 r4;
    u32 r5;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r15;

    r10 = (u32)param_1;
    r15 = 0x8cffdfe4u;
    wr32(r15, param_2);
    r5 = rd32(r10 + 0x10c);
    r4 = rd32(r5 + 0x20c);
    r11 = rd32(r5 + 0x210);
    if (r11 != 0 && rd32(r4 + 0x28) != 0) {
        r12 = rd32(r4 + 0x28);
        r13 = rd32(r4 + 0x2c);
        if ((s32)r12 > 0) {
            do {
                args.r[0] = r4;
                args.r[1] = r5;
                args.r[2] = r6;
                args.r[3] = r7;
                args.rlo[0] = rd32(r13 + 4);
                args.rlo[1] = rd32(r11 + 0x38);
                r4 = tc_call(0x8c067dc0u, &args);
                if (r4 == rd32(r13 + 8)) {
                    r5 = rd32(r13);
                    r6 = rd32(r15);
                    r4 = r10;
                    args.r[0] = r4;
                    args.r[1] = r5;
                    args.r[2] = r6;
                    args.r[3] = r7;
                    tc_call(0x8c018860u, &args);
                }
                r12 = r12 - 1u;
                r13 = r13 + 12u;
            } while ((s32)r12 > 0);
        }
        wr32(r11 + 0x38, rd32(r11 + 0x38) + 1u);
    }
}
