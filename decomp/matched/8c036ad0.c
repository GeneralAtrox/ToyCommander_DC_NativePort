#include "tc_rt.h"

void fn_8c036ad0(s32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_2;
    u32 v264;
    u32 v268;
    f32 f;

    args.r[0] = r13;
    (void)tc_call(0x8c01a4ce, &args);
    (void)tc_call(0x8c0362c4, &args);
    if (param_3 == 0) {
        return;
    }
    v264 = rd32(r13 + 264);
    v268 = rd32(r13 + 268);
    (void)tc_call(0x8c036670, &args);
    (void)tc_call(0x8c03632e, &args);
    (void)tc_call(0x8c036434, &args);
    f = rdf32(v268 + 348);
    args.r[0] = v264;
    args.fr[0] = f;
    (void)tc_call(0x8c01430c, &args);
    args.r[0] = r13;
    (void)tc_call(0x8c03a4b0, &args);
    (void)tc_call(0x8c039cd4, &args);
    (void)tc_call(0x8c036898, &args);
}
