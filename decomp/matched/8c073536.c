#include "tc_rt.h"

void fn_8c073536(void)
{
    TcArgs args;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 i;

    /* sts.l PR,@-r15: r15 = 0x8cffdffc. PR value is not accessible through the runtime. */
    wr32(0x8cffdffcu, 0u);

    r2 = 0x8c0a89b0u;
    r3 = rd32(r2);
    if (r3 == 0u) {
        /* bt 0x8c073558: lds.l @r15+,PR; rts (no further memory effects) */
        return;
    }

    /* LAB_8c073540 */
    r2 = 0x8c0a76d0u;          /* r0 = global address */
    r3 = rd32(r2);             /* mov.l @r0,r3 */
    r1 = 0x8c0a271cu;          /* string pointer "FPS %02d" */
    /* mov.l r3,@-r15 : r15 = 0x8cffdff8 */
    wr32(0x8cffdff8u, r3);
    /* mov.l r1,@-r15 : r15 = 0x8cffdff4 */
    wr32(0x8cffdff4u, r1);

    /* fmov.s @r3,fr5 with r3 = 0x8c0a89b8 */
    r3 = 0x8c0a89b8u;
    args.fr[1] = rdf32(r3);
    /* delay slot: fmov.s @r2,fr4 with r2 = 0x8c0a89b4 */
    r2 = 0x8c0a89b4u;
    args.fr[0] = rdf32(r2);

    for (i = 0u; i < 4u; i++) {
        args.r[i] = 0u;
        args.rlo[i] = 0u;
    }
    for (i = 2u; i < 8u; i++) {
        args.fr[i] = 0.0f;
    }
    /* stack arguments: s[N] = word at @(4N,r15), r15 = 0x8cffdff4 at the call */
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(0x8cffdff4u + 4u * i);
    }

    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0531c4u, &args);

    /* add #8,r15 ; lds.l @r15+,PR ; rts : PR slot at 0x8cffdffc is only read back */
}
