#include "tc_rt.h"

void fn_8c041c08(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 p;
    u32 r2;
    u32 r10;
    u32 r13;
    s32 r12;

    (void)tc_call(0x8c057ac0, &args);

    p = rd32(0x8c0c78a0);
    r13 = rd32(p + 460);
    if (r13 != 0) {
        r12 = (s32)rd32(p + 412);
        while (r12 > 0) {
            r10 = r13;
            if (r10 != 0) {
                if (rd32(0x8c0a7788) == 2) {
                    args.r[0] = r10;
                    (void)tc_call(0x8c058d26, &args);
                }
                args.r[0] = r10;
                args.r[1] = 0x28;
                (void)tc_call(0x8c04eed8, &args);
            }
            r12 = r12 - 1;
            r13 = r13 + 60;
        }
    }

    p = rd32(0x8c0c78a0);
    r2 = rd32(p + 464);
    r13 = 0;
    if (r2 != 0) {
        args.r[0] = r2 - 4;
        (void)tc_call(0x8c049f80, &args);
        p = rd32(0x8c0c78a0);
        wr32(p + 464, r13);
    }

    p = rd32(0x8c0c78a0);
    r2 = rd32(p + 212);
    wr32(0x8c0d644c, r2);

    p = rd32(0x8c0c78a0);
    wr32(p + 212, r13);

    p = rd32(0x8c0c78a0);
    wr32(p + 468, r13);
    p = rd32(0x8c0c78a0);
    wr32(p + 472, r13);
    p = rd32(0x8c0c78a0);
    wr32(p + 476, r13);
    p = rd32(0x8c0c78a0);
    wr32(p + 480, r13);
    p = rd32(0x8c0c78a0);
    wr32(p + 484, r13);
    p = rd32(0x8c0c78a0);
    wr32(p + 488, r13);
}
