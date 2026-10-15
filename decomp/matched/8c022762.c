#include "tc_rt.h"

void fn_8c022762(s32 param_1, f32 param_fr4)
{
    TcArgs args;
    u32 addr;
    f32 fr3;

    if (param_1 >= 1) {
        args.r[0] = (u32)param_1;
        args.r[1] = 0;
        args.r[2] = 0;
        args.r[3] = 0;
        args.fr[0] = param_fr4;
        args.fr[1] = 1.0f;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        args.s[0] = 0;
        args.s[1] = 0;
        args.s[2] = 0;
        args.s[3] = 0;
        args.s[4] = 0;
        args.s[5] = 0;
        args.s[6] = 0;
        args.s[7] = 0;
        tc_call(0x8c0228a0, &args);

        addr = rd32(0x8c0a5a8c);
        addr = addr - 1u;
        addr = addr * 60u;
        addr = addr + 0x8c0c7fccu;
        fr3 = rdf32(0x8c022800);
        wrf32(addr + 0x1cu, fr3);
        fr3 = rdf32(0x8c022804);
        wrf32(addr + 0x20u, fr3);
        wr32(0x8c0a5aa8, 0);
    }
}
