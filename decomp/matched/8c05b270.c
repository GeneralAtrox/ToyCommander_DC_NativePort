#include "tc_rt.h"

/* Copies the 8 words at @(0,r15)..@(28,r15) into the callee stack argument slots. */
static void fill_frame_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c05b270(s32 param_2, s32 param_3, s32 param_4)
{
    u32 a = (u32)param_2;   /* r4 */
    u32 b = (u32)param_3;   /* r5 -> r13 */
    u32 c = (u32)param_4;   /* r6 */
    u32 sp = 0x8cffdfd4u;   /* r15 after the three pushes and add #-0x20 */
    f32 fr2;
    f32 fr3;
    f32 fr4;
    TcArgs t1 = {0};
    TcArgs t2 = {0};
    TcArgs t3 = {0};
    TcArgs t4 = {0};

    fr4 = rdf32(0x8c05b2f8u);
    fr2 = rdf32(b + 0x4cu);
    fr3 = rdf32(c + 0x4cu);
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr4;
    wrf32(sp + 4u, fr2);

    fr2 = rdf32(b + 0x50u);
    fr3 = rdf32(c + 0x50u);
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr4;
    wrf32(sp, fr2);

    fr4 = rdf32(a + 0x18u);
    t1.r[0] = sp + 8u;
    t1.r[1] = a + 0xcu;
    t1.fr[0] = fr4;
    fill_frame_args(&t1, sp);
    tc_call(0x8c05a85cu, &t1);

    fr4 = 1.0f;
    fr3 = rdf32(sp + 4u);
    if (fr3 > fr4) {
        wrf32(sp + 4u, fr4);
    }
    fr3 = rdf32(sp);
    if (fr3 > fr4) {
        wrf32(sp, fr4);
    }

    t2.r[0] = sp + 0x14u;
    t2.r[1] = a;
    t2.r[2] = b + 0x24u;
    fill_frame_args(&t2, sp);
    tc_call(0x8c05a894u, &t2);

    t3.r[0] = b;
    t3.r[1] = sp + 8u;
    fill_frame_args(&t3, sp);
    tc_call(0x8c05a8eau, &t3);

    t4.fr[1] = rdf32(sp);
    t4.fr[0] = rdf32(sp + 4u);
    t4.r[0] = a + 0x1cu;
    t4.r[1] = b;
    t4.r[2] = sp + 0x14u;
    t4.r[3] = a + 0xcu;
    fill_frame_args(&t4, sp);
    tc_call(0x8c05ac92u, &t4);
}
