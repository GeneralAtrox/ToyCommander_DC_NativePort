#include "tc_rt.h"

void fn_8c060e20(void)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 out = 0x8c0fd65cu;
    u32 blk = 0x8c0fd62cu;
    u32 g1 = 0x8c0fd614u;
    u32 g2 = 0x8c0fd618u;
    f32 f0;
    f32 f2;
    f32 f3;

    a.r[0] = 0x8c0fd5bcu;
    (void)tc_callf(0x8c0613ccu, &a);

    a.r[0] = 0x8c0fd5e0u;
    tc_call(0x8c063588u, &a);

    a.r[0] = 0x8c0fd5a4u;
    f0 = tc_callf(0x8c061270u, &a);
    wrf32(out, f0);

    wrf32(blk, 1.0f);
    wrf32(blk + 4, 0.0f);
    f3 = rdf32(g1);
    f3 = -f3;
    wrf32(blk + 8, f3);

    a.r[0] = blk;
    a.r[1] = blk;
    tc_call(0x8c0612f4u, &a);

    f3 = rdf32(blk);
    f3 = -f3;
    wrf32(blk + 12, f3);
    wrf32(blk + 16, 0.0f);
    f3 = rdf32(blk + 8);
    wrf32(blk + 20, f3);

    a.r[0] = blk;
    a.r[1] = blk;
    tc_call(0x8c061bc8u, &a);

    a.r[0] = blk;
    f0 = tc_callf(0x8c061270u, &a);
    wrf32(out + 4, f0);

    a.r[0] = blk + 12;
    a.r[1] = blk + 12;
    tc_call(0x8c061bc8u, &a);

    a.r[0] = blk + 12;
    f0 = tc_callf(0x8c061270u, &a);
    wrf32(out + 8, f0);

    wrf32(blk + 24, 0.0f);
    wrf32(blk + 28, 1.0f);
    f3 = rdf32(g2);
    f3 = -f3;
    wrf32(blk + 32, f3);

    a.r[0] = blk + 24;
    a.r[1] = blk + 24;
    tc_call(0x8c0612f4u, &a);

    wrf32(blk + 36, 0.0f);
    f2 = rdf32(blk + 28);
    f2 = -f2;
    wrf32(blk + 40, f2);
    f3 = rdf32(blk + 32);
    wrf32(blk + 44, f3);

    a.r[0] = blk + 24;
    a.r[1] = blk + 24;
    tc_call(0x8c061bc8u, &a);

    a.r[0] = blk + 24;
    f0 = tc_callf(0x8c061270u, &a);
    wrf32(out + 12, f0);

    a.r[0] = blk + 36;
    a.r[1] = blk + 36;
    tc_call(0x8c061bc8u, &a);

    a.r[0] = blk + 36;
    f0 = tc_callf(0x8c061270u, &a);
    wrf32(out + 16, f0);
}
