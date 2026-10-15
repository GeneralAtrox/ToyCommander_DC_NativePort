#include "tc_rt.h"

/* Build the call frame: r4..r6 as given, r7 and fr4..fr11 zero, s0..s7 = the words at @(0..28,r15).
 * r15 at the calls is 0x8cffdfe8 (entry r15 0x8cffe000 minus 5 pushes and add #-4). */
static TcArgs mk_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(0x8cffdfe8u + 4 * i);
    }
    return a;
}

static void call_plain(u32 target)
{
    TcArgs a = mk_args(0, 0, 0);

    tc_call(target, &a);
}

u32 fn_8c026d90(void)
{
    TcArgs a;
    u32 r10;
    u32 p;
    u32 x;
    u32 y;
    u32 h;
    u32 ret1;
    u32 ret2;
    f32 fr3;

    call_plain(0x8c04f47a);

    r10 = rd32(0x8c0a76c4);
    wr32(0x8c0a76c8, 8);
    fr3 = rdf32(0x8c026e08);
    wrf32(0x8c0a76cc, fr3);
    wr32(0x8c0a7304, 5);
    wr32(0x8c0a60f4, 0);

    p = rd32(0x8c0c78a0);
    x = rd32(p);
    y = rd32(p + 4);
    wr32(0x8c0fc3c8, x);
    wr32(0x8c0fc3cc, y);
    x = rd32(p + 8);
    wr32(0x8c0fc3d0, x);
    call_plain(0x8c03d160);

    h = rd32(0x8c0a72fc);
    if ((s32)h > 0) {
        a = mk_args(0xd, 0, 0);
        tc_call(0x8c0682d8, &a);
        call_plain(0x8c040bc8);
        if (rd32(0x8c0a72fc) == 2) {
            call_plain(0x8c040bf6);
        }
        r10 = rd32(0x8c0a76c4);
    } else {
        call_plain(0x8c04f2ac);
    }

    a = mk_args(0, 0, 0);
    ret1 = tc_call(0x8c0269d2, &a);
    a = mk_args(ret1, 0, 0);
    ret2 = tc_call(0x8c0498bc, &a);
    wr32(0x8cffdfe8u, ret2);
    call_plain(0x8c035740);

    p = rd32(0x8c0c78a0);
    x = rd32(p + 0xac);
    wr32(p + 0xb4, x);
    wr32(p + 0xb8, x);

    p = rd32(0x8c0c78a0);
    y = rd32(p + 0xac);
    wr32(0x8c0fcfe0, y);
    wr32(0x8c0fcfdc, y);
    call_plain(0x8c043350);

    call_plain(0x8c046814);
    call_plain(0x8c04693c);
    call_plain(0x8c046af8);
    call_plain(0x8c038ec0);
    call_plain(0x8c03e478);
    call_plain(0x8c03d39a);
    call_plain(0x8c03e81c);
    call_plain(0x8c0431de);
    call_plain(0x8c04f4d0);
    call_plain(0x8c04f4ec);

    if (rd32(0x8c0a5b6c) == 0) {
        call_plain(0x8c028ab8);
    }
    call_plain(0x8c04f50c);

    wr32(0x8c0a76c4, r10);
    wr32(0x8c0a76c8, 8);
    fr3 = rdf32(0x8c026f6c);
    wrf32(0x8c0a76cc, fr3);

    if (rd32(0x8c0a72fc) != 0) {
        a = mk_args(0, 0xff000000u, 2000);
        tc_call(0x8c017e54, &a);
    } else if (rd32(0x8c0a5b6c) == 0 && rd32(0x8c0a5ac4) == 0) {
        a = mk_args(0, 0xff000000u, 1000);
        tc_call(0x8c017e54, &a);
    }

    return rd32(0x8cffdfe8u);
}
