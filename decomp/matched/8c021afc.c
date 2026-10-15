#include "tc_rt.h"

/* Stack words at @(0,r15)..@(28,r15) for a call made with r15 == sp: s[k] = word at sp + 4k. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(sp + 4u * k);
    }
}

void fn_8c021afc(s32 param_2, s32 param_3)
{
    u32 r4;
    u32 entry;
    u32 arg5;
    u32 ret;
    TcArgs a1 = { { (u32)param_3, (u32)param_3, 0u, 0u },
                  { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                  { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    TcArgs a2 = { { 0u, 0u, 0u, 0u },
                  { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                  { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };

    if (param_2 == 0 || param_3 == 0) {
        return;
    }

    r4 = (u32)param_2;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* entry = table[(r4 - 1) * 4], table = *(*(0x8c0c78a0) + 456) */
    entry = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + (r4 - 1u) * 4u);

    /* signed test: **(entry + 256) >= 2 */
    if ((s32)rd32(rd32(entry + 256u)) < 2) {
        return;
    }

    /* arg5 = *(entry + 264) + 0x24, stored at @(0,r15) = 0x8cffdff4 */
    arg5 = rd32(entry + 264u) + 0x24u;
    wr32(0x8cffdff4u, arg5);

    if (rd32(0x8c0a7304u) != 0) {
        return;
    }

    /* The saved PR at 0x8cffdffc is not stored here: the value is not visible to this function. */

    /* call 8c040ff2(param_3); @(4,r15) = 0.0f first */
    wrf32(0x8cffdff8u, 0.0f);
    fill_stack_args(&a1, 0x8cffdff4u);
    ret = tc_call(0x8c040ff2u, &a1);

    /* call 8c04ba3a(ret, arg5, 0, 0, fr4 = 0.0f, stack: s0 = 1) with r15 = 0x8cffdff0 */
    wr32(0x8cffdff0u, 1u);
    a2.r[0] = ret;
    a2.r[1] = arg5;
    a2.r[2] = 0u;
    a2.r[3] = 0u;
    a2.fr[0] = 0.0f;
    fill_stack_args(&a2, 0x8cffdff0u);
    (void)tc_call(0x8c04ba3au, &a2);
}
