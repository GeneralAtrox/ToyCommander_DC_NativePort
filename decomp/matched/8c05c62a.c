#include "tc_rt.h"

void fn_8c05c62a(s32 param_r4, u32 param_r5)
{
    /* r15 is 0x8cffe000 at entry; the frame is 0x40 bytes below it (sp = r15 after add #-0x38). */
    u32 sp = 0x8cffe000u - 0x40u;
    u32 r13 = param_r5;
    TcArgs args = {{0}};
    f32 fr4;
    f32 fr5;
    f32 fr6;
    u32 v;
    u32 t;
    u8 b;
    u32 ret;

    wr32(sp, (u32)param_r4);
    args.r[0] = sp + 4;
    args.r[1] = 0x34u;
    (void)tc_call(0x8c04eed8u, &args);

    b = rd8(sp + 4);
    wr8(sp + 4, (u8)(b | 1));
    b = rd8(sp + 4);
    wr8(sp + 4, (u8)(b | 2));

    fr5 = 0.0f;
    fr4 = 1.0f;
    v = rd32(sp);

    if (v == 2u) {
        /* LAB_8c05c674 */
        wrf32(sp + 16, fr5);
        fr6 = fr4;
        wrf32(sp + 12, fr6);
        wrf32(sp + 8, fr6);
    } else if (v == 1u || v == 8u) {
        /* LAB_8c05c686 */
        fr5 = fr4;
        wrf32(sp + 16, fr5);
        wrf32(sp + 12, fr5);
        fr6 = fr4;
        wrf32(sp + 8, fr5);
    } else if (v == 5u) {
        /* LAB_8c05c69a */
        fr6 = fr4;
        wrf32(sp + 16, fr6);
        wrf32(sp + 12, fr5);
        wrf32(sp + 8, fr6);
    } else if (v == 6u) {
        /* LAB_8c05c6ac */
        fr6 = fr5;
        wrf32(sp + 16, fr6);
        wrf32(sp + 12, fr4);
        wrf32(sp + 8, fr6);
    } else if (v == 9u) {
        /* LAB_8c05c6be */
        wrf32(sp + 16, fr4);
        fr6 = fr5;
        wrf32(sp + 12, fr6);
        wrf32(sp + 8, fr6);
    } else {
        /* LAB_8c05c6d0 */
        fr6 = fr5;
        wrf32(sp + 16, fr6);
        wrf32(sp + 12, fr6);
        wrf32(sp + 8, fr4);
    }

    /* LAB_8c05c6e0: copy the 3-word block at sp+8 to sp+20 and pass sp+4 to the next callee */
    t = rd32(sp + 8);
    wr32(sp + 20, t);
    t = rd32(sp + 12);
    wr32(sp + 24, t);
    t = rd32(sp + 16);
    wr32(sp + 28, t);

    args.r[0] = sp + 4;
    ret = tc_call(0x8c07389cu, &args);

    wr32(r13, ret);
    if (ret == 0u) {
        wr32(r13, 0x8c111234u);
    }
}
