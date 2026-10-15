#include "tc_rt.h"

s32 fn_8c04d900(u32 param_r4)
{
    TcArgs args = { 0 };
    u32 entry_sp = 0x8cffe000u;
    u32 frame = entry_sp - 0x410u;
    u32 r0;
    u32 r4;
    u32 r13;
    u32 ret;

    wr32(entry_sp - 4u, sh4_r(13));
    wr32(entry_sp - 8u, sh4_r(12));
    wr32(entry_sp - 12u, sh4_r(11));

    wr32(frame - 4u, frame + 0x100u);
    args.r[0] = param_r4;
    args.r[1] = 0u;
    args.r[2] = frame + 0x300u;
    args.r[3] = frame + 0x200u;
    args.s[0] = frame + 0x100u;
    tc_call(0x8c04cc28u, &args);

    if (rd8(0x8c0df718u) != 0) {
        args.rlo[0] = frame;
        args.rlo[1] = frame + 0x300u;
        tc_call(0x8c081cecu, &args);

        args.r[0] = frame;
        args.r[1] = 0x3au;
        r13 = tc_call(0x8c068304u, &args);
        if (r13 == 0u) {
            r13 = frame;
        }
        while (rd8(r13) == 0x5cu) {
            r13 = r13 + 1u;
        }

        wr16(frame + 0x300u, rd16(0x8c0a0224u));
        args.r[0] = frame + 0x300u;
        args.r[1] = 0x8c0df718u;
        tc_call(0x8c0682e4u, &args);
        args.r[0] = frame + 0x300u;
        args.r[1] = 0x8c0a0224u;
        tc_call(0x8c0682e4u, &args);
        args.r[0] = frame + 0x300u;
        args.r[1] = r13;
        tc_call(0x8c0682e4u, &args);
    }

    if (rd8(frame + 0x300u) != 0) {
        args.r[0] = frame + 0x300u;
        tc_call(0x8c04d6deu, &args);
        args.r[0] = 0x8c0df938u;
        args.r[1] = 0x8c0df504u;
        r0 = tc_call(0x8c04f7b0u, &args);
        if (r0 != 0u) {
            args.r[0] = 0x8c0df504u;
            r4 = tc_call(0x8c04d7f8u, &args);
        } else {
            r4 = rd32(0x8c0df824u);
        }
    } else {
        r4 = rd32(0x8c0df824u);
    }

    r13 = r4;
    if (r13 != 0u) {
        args.r[0] = frame + 0x200u;
        args.r[1] = frame + 0x100u;
        tc_call(0x8c0682e4u, &args);
        args.r[0] = frame + 0x200u;
        args.r[1] = r13;
        r0 = tc_call(0x8c0b30eau, &args);
        if (r0 != 0u) {
            wr32(0x8c0a7594u, 0x800u);
        }
        ret = r0;
    } else {
        ret = 0u;
    }

    return (s32)ret;
}
