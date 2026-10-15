#include "tc_rt.h"

s32 fn_8c076f04(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    u32 frame;
    u32 r12;
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r1;
    u32 mac;
    u32 i;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* r15 after the prologue: 0x8cffe000 - 0x24 */
    frame = 0x8cffdfdcu;
    r12 = (u32)param_r4;

    /* mov #8,r0; fmov fr4,@(r0,r15); mov #0xc,r0; fmov fr5,@(r0,r15) */
    wrf32(frame + 8u, param_fr4);
    wrf32(frame + 12u, param_fr5);

    /* mov.l @(0x20,r12),r13; tst r13,r13; bt -> return -1 */
    r13 = rd32(r12 + 0x20u);
    if (r13 == 0u) {
        return -1;
    }

    /* mov r15,r2; add #0x14,r2; mov.l r2,@-r15 */
    r2 = frame + 0x14u;
    wr32(frame - 4u, r2);

    /* call 0x8c079768 with r4=r12, r5=sp+4 (frame), r6=frame+4, r7=frame+0x10, s0=frame+0x14 */
    args.r[0] = r12;
    args.r[1] = frame;
    args.r[2] = frame + 4u;
    args.r[3] = frame + 0x10u;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    for (i = 2u; i < 8u; i++) {
        args.fr[i] = 0.0f;
    }
    args.s[0] = frame + 0x14u;
    for (i = 1u; i < 8u; i++) {
        args.s[i] = rd32(frame - 4u + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    (void)tc_call(0x8c079768u, &args);

    /* add #4,r15: r15 = frame again. Compare the returned values. */
    fr3 = rdf32(frame);
    fr2 = rdf32(frame + 8u);
    if (fr3 > fr2) {
        return -2;
    }

    fr3 = rdf32(frame + 0x10u);
    fr2 = rdf32(frame + 8u);
    if (fr2 > fr3) {
        return -3;
    }

    fr3 = rdf32(frame + 4u);
    fr2 = rdf32(frame + 0xcu);
    if (fr3 > fr2) {
        return -4;
    }

    fr3 = rdf32(frame + 0x14u);
    fr2 = rdf32(frame + 0xcu);
    if (fr2 > fr3) {
        return -5;
    }

    /* mov.l @(0x14,r12),r2; mov.w 0x8c077088 (0x4000), r3; fldi1 fr4; tst r3,r2; bt/s; fadd fr4,fr4 */
    r2 = rd32(r12 + 0x14u);
    r3 = (u32)(s32)(s16)rd16(0x8c077088u);
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    if ((r3 & r2) == 0u) {
        /* bt taken: LAB_8c076fc6 */
        r5 = 0u;
    } else {
        /* LAB_8c076fb0 */
        fr3 = rdf32(frame);
        fr2 = rdf32(frame + 8u);
        fr2 = fr2 - fr3;
        fr3 = rdf32(r13 + 0x28u);
        fr2 = fr2 + fr4;
        fr2 = fr2 / fr3;
        r5 = (u32)sh4_ftrc(fr2);
    }

    /* LAB_8c076fc8 */
    fr3 = rdf32(frame + 4u);
    fr2 = rdf32(frame + 0xcu);
    fr0 = rdf32(0x8c0fcdfcu);
    fr2 = fr2 - fr3;
    fr1 = rdf32(0x8c07708cu);
    fr0 = fr0 + fr4;
    r2 = rd32(r13 + 0x24u) - 1u;
    fr2 = fr2 + fr1;
    fr2 = fr2 / fr0;
    r4 = (u32)sh4_ftrc(fr2);
    if ((s32)r4 > (s32)r2) {
        /* LAB_8c076fee */
        r4 = r2;
    }
    /* LAB_8c076ff2 (delay slot of bf/s executes on both paths) */
    r6 = rd32(r13 + 0x18u);
    r3 = rd32(r13 + 0x24u);
    r2 = rd32(r13 + 0x0cu);
    mac = r3 * r5;
    r5 = mac;
    r5 = r5 + r6;
    r4 = r4 + r5;
    if ((s32)r4 >= (s32)r2) {
        return -1;
    }
    r1 = rd32(r13 + 0x1cu);
    r6 = r6 + r1;
    if ((s32)r4 >= (s32)r6) {
        return -1;
    }
    return (s32)r4;
}
