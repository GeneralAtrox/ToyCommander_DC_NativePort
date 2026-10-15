#include "tc_rt.h"

u32 fn_8c04362c(void)
{
    u32 r3;
    u32 r4;
    u32 r5;

    r3 = 0x8c0c78a0u;
    r5 = rd32(r3);
    r5 = rd32(r5 + 0xcc);
    r4 = rd32(r5 + 0x54);

    for (;;) {
        /* LAB_8c043638 */
        r3 = rd32(r5 + 0x50);
        if (r4 >= r3) {
            /* LAB_8c043640 */
            r4 = rd32(r5 + 0x4c);
        }
        /* LAB_8c043644 */
        r3 = rd32(r4 + 8);
        if (r3 == 0) {
            break;
        }
        /* LAB_8c043656 */
        r4 = r4 + 0xc;
    }

    /* LAB_8c04364a */
    r3 = r4 + 0xc;
    wr32(r5 + 0x54, r3);
    return r4;
}
