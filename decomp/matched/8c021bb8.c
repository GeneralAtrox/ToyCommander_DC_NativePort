#include "tc_rt.h"

u32 fn_8c021bb8(s32 param_2, s32 param_3)
{
    /* r15 after the prologue: entry 0x8cffe000, minus 4 (r13), 4 (PR), 16 (frame) */
    u32 fp = 0x8cffdfe8u;
    u32 r0;
    u32 r3;
    u32 r4;
    u32 obj;
    TcArgs a1 = {0};
    TcArgs a2 = {0};

    /* mov.l r13,@-r15 and sts.l PR,@-r15 save the caller's r13 and PR, which are not modelled here */
    wr32(fp, (u32)param_3);     /* mov.l r5,@r15: delay slot of bt/s, always runs */
    if (param_2 != 0 && param_3 != 0) {
        r4 = (u32)param_2;
        if (r4 == 0xffffffffu) {
            r4 = rd32(0x8c0a72bcu);
        }
        r0 = rd32(rd32(0x8c0c78a0u) + 456u);
        obj = rd32(r0 + ((r4 - 1u) << 2));
        r0 = rd32(obj + 256u);
        if ((s32)rd32(r0) >= 2) {
            wr32(fp + 12u, 0x8c041fdcu);
            r4 = rd32(obj + 264u);
            r3 = r4 + 0x24u;
            wrf32(fp + 8u, 0.0f);
            wr32(fp + 4u, r3);

            /* jsr 0x8c040ff2 with r4 = [r15] (delay slot) */
            a1.r[0] = rd32(fp);
            r0 = tc_call(0x8c040ff2u, &a1);

            /* mov.l r3,@-r15 with r3 = 0 */
            wr32(fp - 4u, 0u);

            /* jsr 0x8c04ba3a: fr4, r4, r5, r6, r7, s0 */
            a2.fr[0] = rdf32(fp + 8u);
            a2.r[0] = r0;
            a2.r[1] = rd32(fp + 4u);
            a2.r[2] = rd32(fp + 12u);
            a2.r[3] = obj;
            a2.s[0] = rd32(fp - 4u);
            return tc_call(0x8c04ba3au, &a2);
        }
    }
    return 0;
}
