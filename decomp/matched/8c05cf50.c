#include "tc_rt.h"

u32 fn_8c05cf50(s32 param_1)
{
    /* r15 at entry is 0x8cffe000; pushes take 0x24 bytes, so the frame base is 0x8cffe000 - 0x24. */
    u32 frame = 0x8cffe000u - 0x24u;
    TcArgs a = {0};
    TcArgs b = {0};
    TcArgs c = {0};
    TcArgs d = {0};
    u32 t;
    u32 r13v;

    wr32(frame, (u32)param_1);

    /* call 8c060cb8(frame + 4, rd32(param_1 + 0x34)) */
    a.r[0] = frame + 4u;
    a.r[1] = rd32((u32)param_1 + 0x34u);
    (void)tc_call(0x8c060cb8u, &a);

    t = rd32(frame + 8u);
    if (t == 0u) {
        return 0u;
    }

    do {
        /* call 8c0755aa() with r14 as runtime state */
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c0755aaU, &b);

        /* call 8c060cc4(frame + 4, 0x8c072fa8); r13 = its result */
        c.r[0] = frame + 4u;
        c.r[1] = 0x8c072fa8u;
        r13v = tc_call(0x8c060cc4u, &c);

        /* call 8c07564c() with r14 as runtime state */
        d.r[0] = frame + 4u;
        d.r[1] = 0x8c072fa8u;
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c07564cu, &d);
    } while (r13v != 0u);

    return 1u;
}
