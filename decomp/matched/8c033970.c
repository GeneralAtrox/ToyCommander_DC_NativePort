#include "tc_rt.h"

void fn_8c033970(void)
{
    TcArgs a;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r5;
    u32 r13;
    u32 i;

    /* 8c033976..8c03397c: call 8c04eed8(0x8c0c7dc4, 0x10) */
    a.r[0] = 0x8c0c7dc4u;
    a.r[1] = 0x10u;
    tc_call(0x8c04eed8u, &a);

    /* 8c03397e..8c033988: r5 = 0x580, r2 = 5, *(u16 *)0x8c0c7dc4 = 5, call 8c04eed8(0x8c0d45a0, 0x580) */
    r5 = 0x580u;
    r2 = 5u;
    wr16(0x8c0c7dc4u, (u16)r2);
    a.r[0] = 0x8c0d45a0u;
    a.r[1] = r5;
    tc_call(0x8c04eed8u, &a);

    /* 8c03398a..8c033990: call 8c04eed8(0x8c0d4b20, 0x180) */
    a.r[0] = 0x8c0d4b20u;
    a.r[1] = 0x180u;
    tc_call(0x8c04eed8u, &a);

    /* 8c033992..8c033996: call 8c0670f4() */
    a.r[0] = 0u;
    a.r[1] = 0u;
    (void)tc_call(0x8c0670f4u, &a);

    /* 8c033998..8c03399c: call 8c04eed8(0x8c0d4ce4, 0x34) */
    r13 = 0x8c0d4ce4u;
    a.r[0] = r13;
    a.r[1] = 0x34u;
    tc_call(0x8c04eed8u, &a);

    /* 8c03399e..8c0339dc: copy "TOY_COMM." (10 bytes, incl. NUL) from 0x8c09fb08 to r13+0x10 */
    for (i = 0; i < 10u; i++) {
        wr8(r13 + 0x10u + i, rd8(0x8c09fb08u + i));
    }

    /* 8c0339e0..8c0339ee: store 1, 0, 0x8c0d4ca0 at r13+0x1c/+0x20/+0x24; call 8c033600(0x8c0a61c4, 0x8c0d4ca0) */
    r2 = 0u;
    r1 = 0x8c0d4ca0u;
    wr32(r13 + 0x1cu, 1u);
    wr32(r13 + 0x20u, r2);
    wr32(r13 + 0x24u, r1);
    a.r[0] = 0x8c0a61c4u;
    a.r[1] = r1;
    r0 = tc_call(0x8c033600u, &a);

    /* 8c0339f4..8c0339f8: store r0 at r13+0x28; call 8c067a20(r13) */
    wr32(r13 + 0x28u, r0);
    a.r[0] = r13;
    tc_call(0x8c067a20u, &a);

    /* 8c0339fa..8c0339fe: call 8c033600(0x8c0a643d, 0x8c0d4cc0) */
    a.r[0] = 0x8c0a643du;
    a.r[1] = 0x8c0d4cc0u;
    r0 = tc_call(0x8c033600u, &a);

    /* 8c033a02..8c033a0a: store r0 at 0x8c0d4ce0; call 8c0674ea(0, 0x8c0a6c96) */
    wr32(0x8c0d4ce0u, r0);
    a.r[0] = 0u;
    a.r[1] = 0x8c0a6c96u;
    tc_call(0x8c0674eau, &a);

    /* 8c033a0e..8c033a1e: call 8c0675a6(1, 0), (2, 0), (3, 0) */
    a.r[0] = 1u;
    a.r[1] = 0u;
    tc_call(0x8c0675a6u, &a);
    a.r[0] = 2u;
    a.r[1] = 0u;
    tc_call(0x8c0675a6u, &a);
    a.r[0] = 3u;
    a.r[1] = 0u;
    tc_call(0x8c0675a6u, &a);

    /* 8c033a22..8c033a26: call 8c06736a() */
    a.r[0] = 0u;
    a.r[1] = 0u;
    (void)tc_call(0x8c06736au, &a);

    /* 8c033a28..8c033a36: *0x8c0a6028 = *0x8c0e0078 & 1 */
    r2 = rd32(0x8c0e0078u) & 1u;
    wr32(0x8c0a6028u, r2);

    /* 8c033a36..8c033a44: if (*0x8c0a7790 == 0) *0x8c0a6010 = 0; else *0x8c0a6010 = 1 */
    r5 = rd32(0x8c0a7790u);
    if (r5 == 0u) {
        wr32(0x8c0a6010u, 0u);
    } else {
        wr32(0x8c0a6010u, 1u);
    }
}
