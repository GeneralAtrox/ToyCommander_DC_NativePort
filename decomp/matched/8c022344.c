#include "tc_rt.h"

void fn_8c022344(s32 param_1, s32 param_2)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes r13, r12 and PR, then subtracts 4.
     * sp is the spill slot @r15 used around the first call. The saved-register slots are not
     * written here: their entry contents are not known to this function. */
    u32 sp = 0x8cffdff0u;
    u32 entry_sp = 0x8cffe000u;
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r12 = r5;
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r1;
    u32 iVar2;
    u32 result;
    u32 i;
    TcArgs args = {0};

    if (r12 == 0u) {
        return;
    }
    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r13 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + ((r4 - 1u) << 2));
    r2 = rd32(r13 + 0x100u);
    r2 = rd32(r2);
    if ((s32)r2 < 5) {
        return;
    }
    r4 = rd32(r13 + 0x10cu);
    r3 = rd32(r4 + 0x54u);
    if (r3 == r12) {
        return;
    }
    wr32(r4 + 0x54u, r12);
    iVar2 = rd32(r13 + 0x108u);
    wr32(sp, iVar2);
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    args.r[0] = r12;
    args.r[1] = r5;
    result = tc_call(0x8c040f38u, &args);
    r5 = rd32(sp);
    wr32(r5 + 0x34u, result);
    r4 = 0x10u;
    r3 = rd32(r13 + 0x68u);
    r3 = r3 | r4;
    wr32(r13 + 0x68u, r3);
    r2 = rd32(r13 + 0x64u);
    r3 = 0x00800000u;
    if ((r2 & r3) != 0u) {
        r1 = rd32(r13 + 0x64u);
        r2 = 0xfeffffffu;
        r1 = r1 & r2;
        wr32(r13 + 0x64u, r1);
    }
    r3 = rd32(r13 + 0x64u);
    if ((r3 & r4) != 0u) {
        return;
    }
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(entry_sp + 4u * i);
    }
    args.r[0] = r13 + 0xa4u;
    args.r[1] = r5;
    (void)tc_call(0x8c0446e4u, &args);
    return;
}
