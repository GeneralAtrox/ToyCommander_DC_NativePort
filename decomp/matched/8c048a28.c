#include "tc_rt.h"

s32 fn_8c048a28(s32 param_1, s32 param_2)
{
    /* Stack frame of the original: r15 at entry is 0x8cffe000; three pushes (r12, r11, PR)
       and add #-0x14 give r15 = 0x8cffdfe0. Slot @(0,r15) holds the running pointer, which
       the helpers receive by address and may change, so it is re-read from guest memory. */
    u32 frame = 0x8cffdfe0u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 table = rd32(rd32(0x8c0c78a0u) + 0x150u);
    u32 base = rd32(table + ((((u32)param_1) - 1u) << 2));
    u32 psVar2;
    u32 aligned;
    s32 sv;

    wr32(frame + 0x10u, (u32)param_2);
    wr32(frame + 0x8u, (u32)param_1);
    wr32(frame + 0x4u, table);
    wr32(frame + 0xcu, base);
    wr32(frame, base);

    for (;;) {
        psVar2 = rd32(frame);
        aligned = (psVar2 + 1u) & 0xfffffffeu;
        wr32(frame, aligned);
        sv = (s16)rd16(aligned);
        wr32(frame, aligned + 2u);

        if (sv == 0x107) {
            return -1;
        }
        if (sv == 0x108) {
            args.r[0] = frame;
            if ((s32)tc_call(0x8c048914u, &args) == (s32)rd32(frame + 0x10u)) {
                return (s32)(psVar2 - base);
            }
            continue;
        }
        if (sv == 0x10b) {
            args.r[0] = frame;
            (void)tc_callf(0x8c0489a8u, &args);
            continue;
        }
        if (sv == 0x109 || sv == 0x10a) {
            args.r[0] = frame;
            (void)tc_call(0x8c048914u, &args);
            continue;
        }
        return -1;
    }
}
