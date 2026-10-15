#include "tc_rt.h"

/* cmp/str Rm,R6 with R6 == 0: T is set when any byte of w is zero. */
static u32 has_zero_byte(u32 w)
{
    if ((w & 0x000000FFu) == 0u || (w & 0x0000FF00u) == 0u ||
        (w & 0x00FF0000u) == 0u || (w & 0xFF000000u) == 0u) {
        return 1u;
    }
    return 0u;
}

void fn_8c067e88(u32 param_1, u32 param_r0, u32 param_r1)
{
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 sp;
    u32 p;
    u8 b;

    r0 = param_r0;
    r1 = param_r1;

    /* mov.l r3,@-r15 / mov.l r4,@-r15. The caller's r3 is not an input, so it is stored as 0. */
    sp = 0x8cffe000u;
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, param_1);

    r3 = (r1 & 3u) | (r0 & 3u);
    if (r3 == 0u) {
        goto LAB_8c067ecc;
    }

    /* LAB_8c067e9a: byte copy. */
    b = rd8(r1);
    r1 = r1 + 1u;
    p = r0;
LAB_8c067ea0:
    wr8(p, b);
    if (b == 0u) {
        goto LAB_8c067ec4;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 1u, b);
    if (b == 0u) {
        goto LAB_8c067ec4;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 2u, b);
    if (b == 0u) {
        goto LAB_8c067ec4;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 3u, b);
    if (b == 0u) {
        goto LAB_8c067ec4;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    p = p + 4u;
    goto LAB_8c067ea0;
LAB_8c067ec4:
    return;

    /* LAB_8c067ecc: jmp to LAB_8c081cf0 (fn_8c081cec), a shared tail that is part of this function. */
LAB_8c067ecc:
    /* mov.l r5,@-r15 / mov.l r6,@-r15. Their entry values are not inputs, so they are stored as 0. */
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0u);
    p = r0;
    r4 = rd32(r1);
    r1 = r1 + 4u;
LAB_8c081cfa:
    if (has_zero_byte(r4) != 0u) {
        goto LAB_8c081d28;
    }
    r5 = rd32(r1);
    r1 = r1 + 4u;
    wr32(p, r4);
    if (has_zero_byte(r5) != 0u) {
        goto LAB_8c081d1e;
    }
    r4 = rd32(r1);
    r1 = r1 + 4u;
    wr32(p + 4u, r5);
    if (has_zero_byte(r4) != 0u) {
        goto LAB_8c081d22;
    }
    r5 = rd32(r1);
    r1 = r1 + 4u;
    wr32(p + 8u, r4);
    if (has_zero_byte(r5) != 0u) {
        goto LAB_8c081d26;
    }
    r4 = rd32(r1);
    r1 = r1 + 4u;
    wr32(p + 12u, r5);
    p = p + 16u;
    goto LAB_8c081cfa;
LAB_8c081d1e:
    p = p + 4u;
    goto LAB_8c081d28;
LAB_8c081d22:
    p = p + 8u;
    goto LAB_8c081d28;
LAB_8c081d26:
    p = p + 12u;
LAB_8c081d28:
    r1 = r1 - 4u;
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p, b);
    if (b == 0u) {
        goto LAB_8c081d48;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 1u, b);
    if (b == 0u) {
        goto LAB_8c081d48;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 2u, b);
    if (b == 0u) {
        goto LAB_8c081d48;
    }
    b = rd8(r1);
    r1 = r1 + 1u;
    wr8(p + 3u, b);
LAB_8c081d48:
    return;
}
