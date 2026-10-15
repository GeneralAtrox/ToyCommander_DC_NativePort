#include "tc_rt.h"

u32 fn_8c092220(u32 param_1, u32 param_2)
{
    u32 r7;
    u32 r6;
    u32 r13;
    u32 w;
    u32 type;

    /* mov.l r13,@-r15 ; add #-4,r15 */
    r13 = sh4_r(13);
    wr32(0x8cffdffcu, r13);

    /* tst r5,r5 ; bt -> return 0 */
    if (param_2 == 0) {
        return 0;
    }

    /* the two zero stores at entry */
    wr32(param_2 + 0x1c, 0);
    wr32(param_2 + 0x20, 0);

    /* optional GBIX header skip */
    r7 = param_1;
    if (rd32(r7) == 0x58494247u) {
        r7 = rd32(r7 + 4) + r7 + 8;
    }

    /* PVRT magic check */
    if (rd32(r7) != 0x54525650u) {
        return 0;
    }

    r7 = r7 + 8;
    w = rd32(r7);
    type = w & 0xffu;
    wr32(0x8cffdff8u, type);

    r13 = w & 0xff00u;
    if (r13 == 0x500u || r13 == 0x600u || r13 == 0x700u || r13 == 0x800u || r13 == 0xb00u) {
        return 0;
    }

    wr32(param_2 + 0, (u32)rd16(r7 + 4));
    wr32(param_2 + 4, (u32)rd16(r7 + 6));

    /* delay slot of bt/s always executes: r13 = 5 */
    r13 = 5;
    if (type == 0) {
        wr32(param_2 + 0x8, 1);
        wr32(param_2 + 0xc, r13);
        wr32(param_2 + 0x10, r13);
        wr32(param_2 + 0x14, r13);
    } else if (type == 1) {
        wr32(param_2 + 0x8, 0);
        wr32(param_2 + 0xc, r13);
        wr32(param_2 + 0x10, 6);
        wr32(param_2 + 0x14, r13);
    } else if (type == 2 || type == 4) {
        r6 = (type == 2) ? 4u : 0u;
        wr32(param_2 + 0x8, r6);
        wr32(param_2 + 0xc, r6);
        wr32(param_2 + 0x10, r6);
        wr32(param_2 + 0x14, r6);
    } else {
        return 0;
    }

    /* tail: r2 = r7+8 ; 0x20 = r2 ; 0x1c = @r7 ; return param_1 */
    wr32(param_2 + 0x20, r7 + 8);
    wr32(param_2 + 0x1c, rd32(r7));
    return param_1;
}
