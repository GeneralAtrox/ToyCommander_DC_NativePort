#include "tc_rt.h"

/* Subtracts 192 from the global at addr when it is non-zero. */
static void sub_192_if_set(u32 addr)
{
    if (rd32(addr) != 0) {
        wr32(addr, rd32(addr) - 192);
    }
}

/* Adds (scale_addr << 5) to the global at addr when it is non-zero. */
static void add_scaled_if_set(u32 addr, u32 scale_addr)
{
    if (rd32(addr) != 0) {
        wr32(addr, rd32(addr) + (rd32(scale_addr) << 5));
    }
}

/* One call to 0x8c04f090 with r4..r6 set; the callee's r0 is not used. */
static void call_8c04f090(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {{0}};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    (void)tc_call(0x8c04f090u, &args);
}

u32 fn_8c057c5c(void)
{
    TcArgs args = {{0}};
    u32 ret;
    u32 ptr;
    u32 a;
    u32 f;

    /* Entry pushes: r13, r12, r11, r10, r9, r8 (PR is pushed last). */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));

    ret = tc_call(0x8c057514u, &args);
    if (ret == 0) {
        return 0;
    }

    ptr = rd32(0x8c1128a8u);
    wr32(ptr, sh4_r(14));

    sub_192_if_set(0x8c0fce04u);
    sub_192_if_set(0x8c0fce08u);
    sub_192_if_set(0x8c0fce0cu);
    sub_192_if_set(0x8c0fce10u);
    sub_192_if_set(0x8c0fce14u);

    f = 0x8c0fcec8u;
    a = rd32(0x8c0fce04u);
    if (rd32(f + 0x28) != 0 && rd32(f) != a) {
        if (a != 0) {
            call_8c04f090(a, rd32(f), rd32(f + 0x14));
        }
        if (rd32(0x8c0fce08u) != 0) {
            call_8c04f090(rd32(0x8c0fce08u), rd32(f + 0x4), rd32(f + 0x18));
        }
        if (rd32(0x8c0fce0cu) != 0) {
            call_8c04f090(rd32(0x8c0fce0cu), rd32(f + 0x8), rd32(f + 0x1c));
        }
        if (rd32(0x8c0fce10u) != 0) {
            call_8c04f090(rd32(0x8c0fce10u), rd32(f + 0xc), rd32(f + 0x20));
        }
        if (rd32(0x8c0fce14u) != 0) {
            call_8c04f090(rd32(0x8c0fce14u), rd32(f + 0x10), rd32(f + 0x24));
        }
        wr32(f + 0x28, rd32(f + 0x28) - 1);
    }

    add_scaled_if_set(0x8c0fce04u, f + 0x14);
    add_scaled_if_set(0x8c0fce08u, f + 0x18);
    add_scaled_if_set(0x8c0fce0cu, f + 0x1c);
    add_scaled_if_set(0x8c0fce10u, f + 0x20);
    add_scaled_if_set(0x8c0fce14u, f + 0x24);

    sh4_set_r(14, rd32(0x8c0fce04u));
    wr32(0x8c1128a8u, 0x8c0fce04u);
    return 1;
}
