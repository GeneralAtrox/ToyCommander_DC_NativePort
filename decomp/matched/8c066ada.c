#include "tc_rt.h"

/* One slot block: r13 = base. Calls the function pointer stored at 0x8c0fd7bc
 * with r4 = base, then rewrites the two words at base+4 and base+8. */
static void visit_slot(u32 base)
{
    TcArgs args = { { 0 }, { 0 } };
    u32 fn;
    u32 a;
    u32 b;
    u32 x;

    fn = rd32(0x8c0fd7bc);
    a = rd32(base);
    args.r[0] = base;
    tc_call(fn, &args);
    b = rd32(base);
    x = a ^ b;
    wr32(base + 4, b & x);
    wr32(base + 8, a & x);
}

void fn_8c066ada(void)
{
    TcArgs args = { { 0 }, { 0 } };
    u32 base;

    if (rd32(0x8c0fd7bc) == 0) {
        return;
    }
    if (rd32(0x8c0a76ac) != 0) {
        return;
    }

    tc_call(0x8c0b367e, &args);

    /* The original loop runs once (r10 = 4, four decrements per pass). */
    base = 0x8c0fd7c8;
    if ((rd32(base + 0x28) & 0x80000000u) == 0) {
        visit_slot(base);
    }
    base += 0x30;
    if ((rd32(base + 0x28) & 0x80000000u) == 0) {
        visit_slot(base);
    }
    base += 0x30;
    if ((rd32(base + 0x28) & 0x80000000u) == 0) {
        visit_slot(base);
    }
    base += 0x30;
    if ((rd32(base + 0x28) & 0x80000000u) == 0) {
        visit_slot(base);
    }

    wr32(0x8c0a76ac, 1);
}
