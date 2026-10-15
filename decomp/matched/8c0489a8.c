#include "tc_rt.h"

f32 fn_8c0489a8(u32 param_r4)
{
    u32 p;
    u32 a;
    s16 s;
    f32 f;

    p = rd32(param_r4);
    p = (p + 1) & 0xfffffffeu;
    wr32(param_r4, p);
    s = (s16)rd16(p);
    wr32(param_r4, rd32(param_r4) + 2);

    if (s == 182) {
        a = rd32(param_r4);
        a = (a + 3) & 0xfffffffcu;
        wr32(param_r4, a);
        f = rdf32(a);
        wr32(param_r4, rd32(param_r4) + 4);
        return f;
    }
    if (s == 163) {
        return 0.0f;
    }
    if (s == 166) {
        return -1.0f;
    }
    return 0.0f;
}
