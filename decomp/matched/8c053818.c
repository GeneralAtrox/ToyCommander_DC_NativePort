#include "tc_rt.h"

void fn_8c053818(void)
{
    TcArgs args = {{0}};
    u32 v;
    u32 a;

    /* r15 = 0x8cffe000 at entry. The pushes of r13, r12 and PR are not written: their values
       are not visible through tc_rt.h. add #-8,r15 leaves r15 = 0x8cffdfec. */

    /* "System" */
    args.r[0] = 0x8c0a071c;
    tc_call(0x8c04c7ae, &args);

    /* "NumDevice" */
    v = rd32(0x8c111230);
    wr32(0x8cffdff0, v);
    wr32(0x8cffdfec, 0x8c0a0724);
    args.r[0] = v;
    a = tc_call(0x8c04ea84, &args);
    args.r[0] = 0x8c0a0724;
    args.r[1] = a;
    tc_call(0x8c04c7ea, &args);

    /* "NumMode" */
    v = rd32(0x8c111eec);
    wr32(0x8cffdfec, v);
    wr32(0x8cffdff0, 0x8c0a0730);
    args.r[0] = v;
    a = tc_call(0x8c04ea84, &args);
    args.r[0] = 0x8c0a0730;
    args.r[1] = a;
    tc_call(0x8c04c7ea, &args);

    /* "ModeDesiredBpp" */
    v = rd32(0x8c0fc438);
    wr32(0x8cffdff0, v);
    wr32(0x8cffdfec, 0x8c0a0738);
    args.r[0] = v;
    a = tc_call(0x8c04ea84, &args);
    args.r[0] = 0x8c0a0738;
    args.r[1] = a;
    tc_call(0x8c04c7ea, &args);

    /* "ClsMode" */
    v = rd8(0x8c0a76e8);
    wr32(0x8cffdff0, v);
    wr32(0x8cffdfec, 0x8c0a0748);
    args.r[0] = v;
    a = tc_call(0x8c04ea84, &args);
    args.r[0] = 0x8c0a0748;
    args.r[1] = a;
    tc_call(0x8c04c7ea, &args);

    /* "FullScreen" */
    v = rd32(0x8c0a7798);
    wr32(0x8cffdff0, v);
    wr32(0x8cffdfec, 0x8c0a0750);
    args.r[0] = v;
    a = tc_call(0x8c04ea84, &args);
    args.r[0] = 0x8c0a0750;
    args.r[1] = a;
    tc_call(0x8c04c7ea, &args);

    /* tail call (jmp @r2) to 0x8c04c7ae with r4 = 0x8c0a075c */
    args.r[0] = 0x8c0a075c;
    tc_call(0x8c04c7ae, &args);
    return;
}
