#include "tc_rt.h"

/* One call to 0x8c02872c as made from the path that pushes r11 and r13 before the jsr. */
static void call_8c02872c(u32 *sp, u32 r4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs args = {0};

    *sp -= 4u;
    wr32(*sp, 1u);              /* mov.l r11,@-r15 */
    *sp -= 4u;
    wr32(*sp, 0xff11429eu);     /* mov.l r13,@-r15 */

    args.r[0] = r4;
    args.r[1] = 0u;
    args.r[2] = 1u;
    args.r[3] = 0xffffe700u;
    args.fr[0] = 1.0f;          /* fldi1 fr4 */
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.s[0] = rd32(*sp);
    args.s[1] = rd32(*sp + 4u);
    tc_call(0x8c02872cu, &args);
}

void fn_8c02f330(void)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;
    u32 tbl = 0x8c0d35dcu;      /* r10, and r9 = r10 */
    u32 r2;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* prologue: mov.l r13,@-r15 ... sts.l PR,@-r15 (entry values are not visible to C, stored as 0) */
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;

    wr32(sp, 0x7fff0000u);      /* jsr delay slot: mov.l r3,@r15 */
    tc_call(0x8c02855eu, &args);

    fr8 = rdf32(0x8c02f448u);
    fr7 = rdf32(0x8c02f44cu);
    fr6 = rdf32(0x8c02f450u);
    fr5 = rdf32(0x8c02f454u);
    fr4 = rdf32(0x8c02f458u);
    args.r[0] = rd32(sp);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    tc_call(0x8c0511a2u, &args);

    r2 = rd32(0x8c0a76c4u);
    if ((r2 & 0x200u) != 0u) {
        r2 = rd32(0x8c0a72e4u);
        if (r2 != 0u) {
            /* one call; the bra delay slot is add #8,r15 */
            call_8c02872c(&sp, rd32(tbl + 0x7acu), rdf32(0x8c02f478u),
                          rdf32(0x8c02f474u), rdf32(0x8c02f470u));
            sp += 8u;
        } else {
            /* four calls, each leaving its 8 pushed bytes; add #0x20,r15 at the end */
            call_8c02872c(&sp, rd32(tbl + 0x754u), rdf32(0x8c02f478u),
                          rdf32(0x8c02f480u), rdf32(0x8c02f470u));
            call_8c02872c(&sp, rd32(tbl + 0x758u), rdf32(0x8c02f478u),
                          rdf32(0x8c02f474u), rdf32(0x8c02f470u));
            call_8c02872c(&sp, rd32(tbl + 0x75cu), rdf32(0x8c02f478u),
                          rdf32(0x8c02f484u), rdf32(0x8c02f470u));
            call_8c02872c(&sp, rd32(tbl + 0x760u), rdf32(0x8c02f478u),
                          rdf32(0x8c02f488u), rdf32(0x8c02f470u));
            sp += 0x20u;
        }
    }
}
