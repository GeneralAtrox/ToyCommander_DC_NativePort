#include "tc_rt.h"

void fn_8c03d6ba(f32 param_1)
{
    u32 r4;
    s32 r6;

    r4 = 0x8c0d5904u;
    r6 = 4;
    do {
        if ((rd32(r4) & 0xbu) != 0u) {
            wrf32(r4 + 0x28u, rdf32(r4 + 0x28u) * param_1);
            wrf32(r4 + 0x54u, rdf32(r4 + 0x54u) * param_1);
        }
        r6 = r6 - 1;
        r4 = r4 + 0x26cu;

        if ((rd32(r4) & 0xbu) != 0u) {
            wrf32(r4 + 0x28u, rdf32(r4 + 0x28u) * param_1);
            wrf32(r4 + 0x54u, rdf32(r4 + 0x54u) * param_1);
        }
        r6 = r6 - 1;
        r4 = r4 + 0x26cu;

        if ((rd32(r4) & 0xbu) != 0u) {
            wrf32(r4 + 0x28u, rdf32(r4 + 0x28u) * param_1);
            wrf32(r4 + 0x54u, rdf32(r4 + 0x54u) * param_1);
        }
        r6 = r6 - 1;
        r4 = r4 + 0x26cu;

        if ((rd32(r4) & 0xbu) != 0u) {
            wrf32(r4 + 0x28u, rdf32(r4 + 0x28u) * param_1);
            wrf32(r4 + 0x54u, rdf32(r4 + 0x54u) * param_1);
        }
        r6 = r6 - 1;
        r4 = r4 + 0x26cu;
    } while (r6 > 0);
}
