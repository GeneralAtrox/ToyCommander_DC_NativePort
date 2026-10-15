#include "tc_rt.h"

u32 fn_8c018e50(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };
    u32 r0;
    u32 r3;
    u32 r2;
    u32 r1;
    u32 r8;

    /* mov.l @r13,r3 ; add r3,r8 (delay slot of jsr): r8 = G + 216 */
    r3 = rd32(0x8c0c78a0u);
    r8 = 216u + r3;

    /* jsr 0x8c04f0cc with r4 = param_1 (r4 is not changed before the call) */
    args.r[0] = param_1;
    r0 = tc_call(0x8c04f0ccu, &args);

    /* mov.l r0,@r8 */
    wr32(r8, r0);

    /* r0 = 216; r3 = G; r2 = *(r0 + r3); tst r2,r2 */
    r3 = rd32(0x8c0c78a0u);
    r2 = rd32(216u + r3);
    if (r2 == 0u) {
        /* bra 0x8c018e8a with r0 = 0 (delay slot) */
        return 0u;
    }

    /* LAB_8c018e76: *(G + 220) = *(G + 216) */
    r3 = rd32(0x8c0c78a0u);
    r1 = rd32(216u + r3);
    wr32(220u + r3, r1);

    /* *(G + 224) = param_1 (r3 reloaded after the first store) */
    r3 = rd32(0x8c0c78a0u);
    wr32(224u + r3, param_1);

    /* mov r12,r0: return param_1 */
    return param_1;
}
