#include "tc_rt.h"

u32 fn_8c032a54(void)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfe0u; /* r15 after sts.l PR,@-r15 and add #-0x1c,r15 */
    u32 a;
    u32 b;
    u32 d;
    u32 r0;

    r0 = tc_call(0x8c03280eu, &args);
    if (r0 != 0) {
        return 1;
    }

    a = rd32(0x8c0d4ce0u);
    b = 0x8c0d4cc0u;
    d = 0x8c0d4d18u;
    wr32(sp + 0x18u, a);
    wr32(sp + 0x14u, b);
    wr32(sp + 0x10u, 0x8c0327c0u);
    wr32(sp + 0x0cu, 0u);
    wr32(sp + 0x08u, 0x580u);
    wr32(sp + 0x04u, d);

    args.r[0] = rd32(0x8c0a7298u);
    args.r[1] = 0x8c09faccu;
    args.r[2] = 0x8c09fadcu;
    args.r[3] = 0x8c09faecu;

    /* Six pushes: each pushes the value that the preceding reads fetched from the frame. */
    wr32(sp - 0x04u, a);
    wr32(sp - 0x08u, b);
    wr32(sp - 0x0cu, 0x8c0327c0u);
    wr32(sp - 0x10u, 0u);
    wr32(sp - 0x14u, 0x580u);
    wr32(sp - 0x18u, d);

    args.s[0] = d;
    args.s[1] = 0x580u;
    args.s[2] = 0u;
    args.s[3] = 0x8c0327c0u;
    args.s[4] = b;
    args.s[5] = a;

    r0 = tc_call(0x8c0675e0u, &args);
    wr32(sp, r0);
    return r0;
}
