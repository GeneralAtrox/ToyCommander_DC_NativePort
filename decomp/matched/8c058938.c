#include "tc_rt.h"

void fn_8c058938(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args;
    u32 base = (u32)param_1;
    u32 mode;
    s32 iVar2;
    s32 iVar2b;
    u32 l10;
    u32 l14;
    u32 l18;
    u32 l1c;

    iVar2 = sh4_ftrc(rdf32(base + 0x28));
    mode = rd32(base + 0x34);
    if (mode == 0) {
        l10 = 0xf800;
        l14 = 0x7e0;
        l18 = 0x1f;
        l1c = 0;
    } else if (mode == 1) {
        l10 = 0x7c00;
        l14 = 0x3e0;
        l18 = 0x1f;
        l1c = 0x8000;
    } else {
        l10 = 0xf00;
        l14 = 0xf0;
        l18 = 0xf;
        l1c = 0xf000;
    }
    iVar2b = sh4_ftrc(rdf32(base + 0x2c));

    args.r[0] = param_3;
    args.r[1] = (u32)iVar2;
    args.r[2] = param_2;
    args.r[3] = (u32)iVar2 << 1;

    /* Stack words at the jsr: @(0,r15)..@(28,r15), where @(28,r15) is the entry word param_2. */
    args.s[0] = (u32)iVar2;
    args.s[1] = (u32)iVar2b;
    args.s[2] = 0x10;
    args.s[3] = l10;
    args.s[4] = l14;
    args.s[5] = l18;
    args.s[6] = l1c;
    args.s[7] = param_2;

    tc_call(0x8c0732c2u, &args);
}
