#include "tc_rt.h"

u32 fn_8c01e15e(u32 param_2)
{
    /* Entry r15 is 0x8cffe000; the pushes of r13 and PR and add #-0x20 leave r15 at 0x8cffdfd8. */
    u32 frame = 0x8cffdfd8u;
    TcArgs a = { { 0 } };
    u32 ra;
    u32 rb;
    u32 rc;
    u32 rd;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;

    a.r[0] = param_2;
    ra = tc_call(0x8c01ca2cu, &a);
    wr32(frame + 0x0u, ra);
    rb = tc_call(0x8c01ca2cu, &a);
    wr32(frame + 0x4u, rb);
    rc = tc_call(0x8c01ca2cu, &a);
    wr32(frame + 0x8u, rc);
    rd = tc_call(0x8c01ca2cu, &a);
    wr32(frame + 0xcu, rd);

    f1 = tc_callf(0x8c01c0e8u, &a);
    wrf32(frame + 0x10u, f1);
    f2 = tc_callf(0x8c01c0e8u, &a);
    wrf32(frame + 0x14u, f2);
    f3 = tc_callf(0x8c01c0e8u, &a);
    wrf32(frame + 0x18u, f3);
    f4 = tc_callf(0x8c01c0e8u, &a);
    wrf32(frame + 0x1cu, f4);
    f5 = tc_callf(0x8c01c0e8u, &a);

    a.r[0] = rd32(frame + 0x0u);
    a.r[1] = rd32(frame + 0x4u);
    a.r[2] = rd32(frame + 0x8u);
    a.r[3] = rd32(frame + 0xcu);
    a.fr[0] = rdf32(frame + 0x10u);
    a.fr[1] = rdf32(frame + 0x14u);
    a.fr[2] = rdf32(frame + 0x18u);
    a.fr[3] = rdf32(frame + 0x1cu);
    a.fr[4] = f5;
    (void)tc_call(0x8c023148u, &a);

    return 0;
}
