#include "tc_rt.h"

void fn_8c052196(void)
{
    u32 sp;
    u32 v;

    /* r15 at entry is 0x8cffe000. The original saves r13 and PR at entry-4 and entry-8;
     * those are the caller's values and are not available here, so those two slots are not written.
     * sp is r15 after the three decrements, i.e. the local at entry-12. */
    sp = 0x8cffe000u - 12u;

    /* Set bit 7 and clear bit 6 of five flag bytes. */
    v = rd8(0x8c0a7712u);
    wr8(0x8c0a7712u, (u8)((v & 0x3fu) | 0x80u));
    v = rd8(0x8c0a7722u);
    wr8(0x8c0a7722u, (u8)((v & 0x3fu) | 0x80u));
    v = rd8(0x8c0a7732u);
    wr8(0x8c0a7732u, (u8)((v & 0x3fu) | 0x80u));
    v = rd8(0x8c0a7752u);
    wr8(0x8c0a7752u, (u8)((v & 0x3fu) | 0x80u));
    v = rd8(0x8c0a7742u);
    wr8(0x8c0a7742u, (u8)((v & 0x3fu) | 0x80u));

    wr32(sp, 0x8c0fc140u);

    if (rd32(0x8c0a7788u) == 2u) {
        TcArgs a1 = { 0 };
        a1.r[0] = rd32(sp) + 0x1cu;
        tc_call(0x8c06b9acu, &a1);
    }

    wr32(sp, 0x8c0fc140u);

    if (rd32(0x8c0a7788u) == 2u) {
        v = rd32(rd32(sp) + 0x4u);
        sp -= 4u;
        wr32(sp, v);
        TcArgs a2 = { 0 };
        a2.s[0] = v;
        tc_call(0x8c06ba08u, &a2);
        sp += 4u;
    }

    wr32(sp, 0x8c0fc140u);

    if (rd32(0x8c0a7788u) == 2u) {
        TcArgs a3 = { 0 };
        a3.r[0] = rd32(rd32(sp) + 0x10u);
        tc_call(0x8c06b994u, &a3);
    }

    wr32(0x8c0fc13cu, 0u);
}
