#include "tc_rt.h"

/* Call with no compared argument registers. */
static void call_v(u32 target)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    (void)tc_call(target, &a);
}

/* Call that compares r4 and r5. */
static u32 call_r(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = r4;
    a.r[1] = r5;
    return tc_call(target, &a);
}

/* Call that compares fr8. */
static void call_fr8(u32 target, f32 fr8)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.fr[4] = fr8;
    (void)tc_call(target, &a);
}

void fn_8c01910c(f32 param_fr8, u32 param_r5)
{
    /* r15 after the prologue: 0x8cffe000 - 4 - 4 - 12. The locals live here. */
    const u32 frame = 0x8cffdfec;
    u32 s;
    u32 p;
    u32 r0;
    u32 r1;
    u32 r2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(0x8cffdffc, sh4_r(13)); /* mov.l r13,@-r15 */
    /* sts.l PR,@-r15 (0x8cffdff8) is not written: PR is not visible here. */

    wr32(0x8c0c78a0, 0x8c0c73d8);
    wr32(0x8c0c73d4, 0x8c0c73d8 + 0x1b0);

    if (rd32(0x8c0a72fc) != 0) {
        call_r(0x8c0682d8, 13, param_r5);
    }

    p = rd32(0x8c0c78a0);
    r1 = rd32(p);
    r0 = rd32(p + 4);
    wr32(0x8c0fc3c8, r1);
    wr32(0x8c0fc3cc, r0);
    wr32(0x8c0fc3d0, rd32(p + 8));

    call_v(0x8c043144);
    call_v(0x8c037326);

    p = rd32(0x8c0c78a0);
    r0 = 0xb4;
    r2 = rd32(p + r0);
    r0 += 4;
    wr32(p + r0, r2);
    r0 -= 4;
    p = rd32(0x8c0c78a0);
    r2 = rd32(p + r0);
    wr32(0x8c0fcfe0, r2);
    wr32(0x8c0fcfdc, r2); /* delay slot of the jsr below: runs first */
    call_v(0x8c037574);

    call_v(0x8c036e98);
    call_fr8(0x8c0370e6, param_fr8);
    call_fr8(0x8c03767e, param_fr8);
    call_v(0x8c037244);
    call_v(0x8c036f02);
    call_v(0x8c037468);
    call_v(0x8c040040);
    call_v(0x8c037424);
    call_v(0x8c0111b0);
    call_v(0x8c0112b6);
    call_v(0x8c017382);
    call_v(0x8c01716c);
    call_v(0x8c0188da);
    call_v(0x8c037e90);

    r0 = rd32(0x8c0a76c8);
    if (r0 != 0) {
        if (rd32(0x8c0a5ac4) != 0) {
            call_v(0x8c04ab72);
            r1 = rd32(0x8c0a72dc);
            call_r(0x8c04be04, 0x8c0d58f4, r1);
        } else {
            s = call_r(0x8c03ffa8, 0, param_r5);
            call_r(0x8c0610f6, s + 0x184, param_r5);

            fr9 = rdf32(s + 0x1a8);
            fr7 = rdf32(s + 0x178);
            fr8 = rdf32(s + 0x1ac);
            fr9 = fr9 - fr7;
            fr7 = 1.0f;
            fr6 = rdf32(s + 0x17c);
            fr5 = rdf32(s + 0x1b0);
            fr4 = rdf32(s + 0x180);
            fr8 = fr8 - fr6;
            fr5 = fr5 - fr4;
            wrf32(frame + 8, fr5);
            wrf32(frame + 4, fr8);
            wrf32(frame, fr9);
            fr3 = rdf32(0x8c0a76cc);
            fr5 = rdf32(frame);
            fr7 = fr7 / fr3;
            fr6 = rdf32(frame + 4);
            fr4 = rdf32(frame + 8);
            fr5 = fr5 * fr7;
            fr6 = fr6 * fr7;
            fr4 = fr4 * fr7;
            wrf32(frame + 8, fr4);
            wrf32(frame + 4, fr6);
            wrf32(frame, fr5);
            fr3 = rdf32(0x8c01933c);
            wrf32(0x8c0a7554, fr3); /* delay slot of the jsr below: runs first */
            call_v(0x8c04ab72);
            call_r(0x8c04bd8a, frame, frame + 4);
        }
        call_v(0x8c0164e4);
    }
}
