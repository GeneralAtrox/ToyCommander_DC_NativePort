#include "tc_rt.h"

s32 fn_8c048a28(s32 param_1, s32 param_2)
{
    /* The original keeps the running pointer in a stack slot (r15) and passes its
       address to the helpers. The real stack address is not visible here, so a fixed
       guest address stands in for it. */
    u32 frame = 0x8cfffe00u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 table = rd32(rd32(0x8c0c78a0u) + 0x150u);
    u32 base = rd32(table + (((u32)param_1 - 1u) << 2));
    u32 cur = base;
    u32 psVar2;
    u32 aligned;
    s32 sv;

    for (;;) {
        psVar2 = cur;
        aligned = (cur + 1u) & 0xfffffffeu;
        sv = (s16)rd16(aligned);
        cur = aligned + 2u;

        if (sv == 0x107) {
            return -1;
        }
        if (sv == 0x108) {
            args.r[0] = frame;
            if ((s32)tc_call(0x8c048914u, &args) == param_2) {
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
