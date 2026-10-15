#include "tc_rt.h"

void fn_8c0520f4(void)
{
    TcArgs args;
    u32 ptr;
    f32 fr4;
    f32 fr5;
    u32 r6;

    /* The sts.l PR,@-r15 push and the lds.l @r15+,PR pop are not modelled:
     * the runtime exposes neither r15 nor PR. */
    ptr = rd32(0x8c0a77f0);
    fr5 = rdf32(0x8c0522a8);
    fr4 = rdf32(0x8c0522ac);
    r6 = rd32(ptr + 0x10);

    args.r[0] = 0x8c0fc140;
    args.r[1] = 0;
    args.r[2] = r6;
    args.r[3] = 0;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = 1.0f;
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

    /* bsr 0x8c052110 */
    (void)tc_call(0x8c052110, &args);

    /* bra 0x8c052196 (tail call) */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c052196, &args);
}
