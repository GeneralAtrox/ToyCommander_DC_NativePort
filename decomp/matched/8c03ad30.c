#include "tc_rt.h"

void fn_8c03ad30(s32 param_1)
{
    u32 r12 = (u32)param_1;
    u32 r4 = rd32(r12 + 0x84u);
    u32 r5 = rd32(r4 + 0x10cu);
    u32 r13 = rd32(r5 + 0x20cu);
    TcArgs args = {0};

    if (r13 == 0u) {
        return;
    }
    if (rd32(0x8c0a5ac4u) != 0u) {
        if ((rd32(r13 + 0x48u) & 0x4000u) == 0u) {
            return;
        }
        args.r[0] = r4;
        args.r[1] = rd32(r13 + 0x84u);
        args.fr[0] = rdf32(r12 + 0x74u);
        args.fr[1] = rdf32(r12 + 0x78u);
        (void)tc_call(0x8c015cb6u, &args);
        return;
    }
    if ((rd32(r13 + 0x48u) & 0x2000u) == 0u) {
        return;
    }
    args.r[0] = r4;
    args.r[1] = rd32(r13 + 0x80u);
    args.fr[0] = rdf32(r12 + 0x74u);
    args.fr[1] = rdf32(r12 + 0x78u);
    (void)tc_call(0x8c015abc, &args);
}
