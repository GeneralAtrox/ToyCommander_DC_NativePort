#include "tc_rt.h"

/* SH-4 shad Rm,Rn: Rn << Rm when Rm >= 0; otherwise arithmetic Rn >> (~Rm & 0x1f) + 1,
 * where a shift of 32 (Rm & 0x1f == 0) fills with the sign bit. */
static u32 shad(u32 rn, u32 rm)
{
    if ((s32)rm >= 0) {
        return rn << (rm & 0x1f);
    }
    if ((rm & 0x1f) == 0) {
        return ((s32)rn < 0) ? 0xffffffffu : 0u;
    }
    return (u32)((s32)rn >> ((~rm & 0x1f) + 1));
}

void fn_8c029f9a(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };
    s32 r0;
    s32 r13;
    s32 r12;
    u32 r11;
    u32 shift;
    u32 addr;
    u32 r1;
    u32 r2;
    u32 r3;

    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    args.r[2] = param_3;
    r0 = (s32)tc_call(0x8c029f4e, &args);

    r13 = param_1;
    r12 = param_2;
    r11 = param_3;

    if (r0 >= (s32)r11) {
        return;
    }

    if (r11 != 0) {
        r2 = (u32)r13 - 1u;
        r3 = shad(1u, r2);
        r2 = rd16(0x8c0a5a5cu);
        r2 = r2 | r3;
        wr16(0x8c0a5a5cu, (u16)r2);
    }

    if (r13 >= 8) {
        if (r12 > 2) {
            return;
        }
        if (r13 == 8 && r12 == 1) {
            shift = 0u;
        } else {
            r13 = 8;
            shift = 2u;
        }
    } else {
        shift = ((u32)r12 - 1u) << 1;
    }

    addr = 0x8c0c7dc4u + (((u32)r13 - 1u) << 1);
    r1 = rd16(addr);
    r2 = shad(3u, shift);
    r2 = ~r2;
    r1 = r1 & r2;
    r11 = r11 & 3u;
    wr16(addr, (u16)r1);
    r2 = rd16(addr);
    r3 = shad(r11, shift);
    r2 = r2 | r3;
    wr16(addr, (u16)r2);
}
