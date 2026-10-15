#include "tc_rt.h"

/* Calls a guest function: r4..r7 = a4..a7, s0..s7 = the words at sp (the caller's r15). */
static u32 call_u(u32 target, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = {0};
    u32 i;

    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &a);
}

/* Failed-step report: "Anim %s ... (%s:%d)" with the name from 8c04ca3c, then "Error: ... (%s)" to r9. */
static void anim_fail(u32 sp, u32 r8, u32 line, u32 fmt, u32 code, u32 errfmt)
{
    u32 name;
    u32 buf;

    sp -= 4;
    wr32(sp, line);
    sp -= 4;
    wr32(sp, 0x8c0a0554u);
    name = call_u(r8, sp, rd32(sp + 8), 0u, 0u, 0u);
    sp -= 4;
    wr32(sp, name);
    sp -= 4;
    wr32(sp, fmt);
    call_u(0x8c06829cu, sp, sp + 0x44, 0u, 0u, 0u);
    wr32(0x8c0dfb50u, code);
    buf = sp + 0x44;
    sp -= 4;
    wr32(sp, buf);
    sp -= 4;
    wr32(sp, errfmt);
    call_u(0x8c06829cu, sp, 0x8c0dfb54u, 0u, 0u, 0u);
}

/* Allocation-failure report: "Anim: can't allocate %ld bytes" with value, then NOT_ENOUGH_MEM. */
static void alloc_fail(u32 sp, u32 value, u32 line)
{
    u32 buf;

    sp -= 4;
    wr32(sp, line);
    sp -= 4;
    wr32(sp, 0x8c0a0554u);
    sp -= 4;
    wr32(sp, value);
    sp -= 4;
    wr32(sp, 0x8c0a0678u);
    call_u(0x8c06829cu, sp, sp + 0x44, 0u, 0u, 0u);
    wr32(0x8c0dfb50u, 1u);
    buf = sp + 0x44;
    sp -= 4;
    wr32(sp, buf);
    sp -= 4;
    wr32(sp, 0x8c0a06a4u);
    call_u(0x8c06829cu, sp, 0x8c0dfb54u, 0u, 0u, 0u);
}

u32 fn_8c04f8ee(u32 param_1)
{
    /* r15 after the prologue: 0x8cffe000 - 28 (pushed registers) - 1076 (frame) */
    u32 sp = 0x8cffdbb0u;
    u32 r8_entry = sh4_r(8);
    u32 r8 = r8_entry;
    u32 r9 = 0x8c0dfb54u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 gptr = 0u;
    u32 ret = 0u;
    u32 magic = 0u;
    u32 t1 = 0u;
    u32 t2 = 0u;
    u32 t3 = 0u;
    u32 i = 0u;
    u32 j = 0u;
    u32 result = 0u;

    wr32(sp, param_1);
    wr32(sp + 0xcu, r12);
    sh4_set_r(8, r8);
    ret = call_u(0x8c04d07au, sp, rd32(sp), 0u, 0u, 0u);
    r8 = 0x8c04ca3cu;
    sh4_set_r(8, r8);
    if (ret != 0u) {
        goto l_8c04f94a;
    }
    anim_fail(sp, r8, 0x36u, 0x8c0a0538u, 2u, 0x8c0a0560u);
    goto l_8c04ff08;

l_8c04f94a:
    ret = call_u(0x8c06e180u, sp, rd32(sp), 0u, 0u, 0u);
    r12 = ret;
    if (r12 != 0u) {
        goto l_8c04f98a;
    }
    anim_fail(sp, r8, 0x3bu, 0x8c0a057cu, 2u, 0x8c0a0560u);
    goto l_8c04ff08;

l_8c04f98a:
    ret = call_u(0x8c06e2e4u, sp, r12, sp + 0x1cu, 4u, 0u);
    if (ret == 4u) {
        goto l_8c04f9c6;
    }
    anim_fail(sp, r8, 0x3fu, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04f9c6:
    magic = rd32(sp + 0x1cu);
    if (magic == 0x21443541u) {
        goto l_8c04fa44;
    }
    anim_fail(sp, r8, 0x42u, 0x8c0a05dcu, 9u, 0x8c0a0604u);
    goto l_8c04ff08;

l_8c04fa44:
    wr32(sp + 0x8u, 0u);
    wr32(sp + 0x14u, 0u);
    wr32(sp + 0x4u, 0u);

l_8c04fa4c:
    ret = call_u(0x8c06e2e4u, sp, r12, sp + 0x1cu, 4u, 0u);
    if (ret == 4u) {
        goto l_8c04fab4;
    }
    if (r12 == 0u) {
        wr32(sp + 0x10u, 0u);
    } else {
        t1 = rd32(r12 + 0x104u);
        t2 = rd32(r12 + 0x108u);
        wr32(sp + 0x10u, t2 - t1);
    }
    ret = call_u(0x8c06e66eu, sp, r12, 0u, 1u, 0u);
    if (ret == rd32(sp + 0x10u)) {
        goto l_8c04fbf4;
    }
    anim_fail(sp, r8, 0x4du, 0x8c0a0620u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04fab4:
    ret = call_u(0x8c06e2e4u, sp, r12, sp + 0x18u, 4u, 0u);
    if (ret == 4u) {
        goto l_8c04faf0;
    }
    anim_fail(sp, r8, 0x52u, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04faf0:
    ret = call_u(0x8c06e66eu, sp, r12, 0u, 1u, 0u);
    wr32(sp + 0x10u, ret);
    magic = rd32(sp + 0x1cu);
    if (magic == 0x21524448u) {
        goto l_8c04fb40;
    }
    if (magic == 0x73444d43u) {
        goto l_8c04fbae;
    }
    if (magic == 0x21494850u) {
        goto l_8c04fbc0;
    }
    if (magic == 0x574f4c46u) {
        goto l_8c04fbd2;
    }
    goto l_8c04fbe2;

l_8c04fb40:
    ret = call_u(0x8c06e2e4u, sp, r12, sp + 0x24u, 4u, 0u);
    if (ret == 4u) {
        goto l_8c04fb7c;
    }
    anim_fail(sp, r8, 0x5cu, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04fb7c:
    if (rd32(sp + 0x24u) == 0x64u) {
        goto l_8c04fbe2;
    }
    anim_fail(sp, r8, 0x5eu, 0x8c0a0650u, 9u, 0x8c0a0604u);
    goto l_8c04ff08;

l_8c04fbae:
    wr32(sp + 0x8u, rd32(sp + 0x18u));
    ret = call_u(0x8c06e66eu, sp, r12, 0u, 1u, 0u);
    wr32(sp + 0x28u, ret);
    goto l_8c04fbe2;

l_8c04fbc0:
    wr32(sp + 0x4u, rd32(sp + 0x18u));
    ret = call_u(0x8c06e66eu, sp, r12, 0u, 1u, 0u);
    wr32(sp + 0x30u, ret);
    goto l_8c04fbe2;

l_8c04fbd2:
    wr32(sp + 0x14u, rd32(sp + 0x18u));
    ret = call_u(0x8c06e66eu, sp, r12, 0u, 1u, 0u);
    wr32(sp + 0x2cu, ret);

l_8c04fbe2:
    call_u(0x8c06e66eu, sp, r12, rd32(sp + 0x10u) + rd32(sp + 0x18u), 0u, 0u);
    goto l_8c04fa4c;

l_8c04fbf4:
    ret = call_u(0x8c04f0ccu, sp, rd32(sp + 0x8u), 0u, 0u, 0u);
    wr32(sp + 0x20u, ret);
    if (ret != 0u) {
        goto l_8c04fc2a;
    }
    alloc_fail(sp, rd32(sp + 0x8u), 0x7du);
    goto l_8c04ff08;

l_8c04fc2a:
    call_u(0x8c06e66eu, sp, r12, rd32(sp + 0x28u), 0u, 0u);
    ret = call_u(0x8c06e2e4u, sp, r12, rd32(sp + 0x20u), rd32(sp + 0x8u), 0u);
    if (ret == rd32(sp + 0x8u)) {
        goto l_8c04fc98;
    }
    anim_fail(sp, r8, 0x82u, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04fc98:
    if (rd32(sp + 0x14u) != 0u) {
        goto l_8c04fca8;
    }
    if (rd32(sp + 0x4u) != 0u) {
        goto l_8c04fca8;
    }
    goto l_8c04fefe;

l_8c04fca8:
    ret = call_u(0x8c0506beu, sp, rd32(sp + 0x20u), 0u, 0u, 0u);
    wr32(sp + 0xcu, ret);
    if (ret != 0u) {
        goto l_8c04fcde;
    }
    anim_fail(sp, r8, 0x8au, 0x8c0a06c0u, 1u, 0x8c0a06a4u);
    goto l_8c04ff08;

l_8c04fcde:
    if (rd32(rd32(sp + 0xcu)) != 0u) {
        goto l_8c04fcea;
    }
    goto l_8c04fefa;

l_8c04fcea:
    wr32(sp + 0x8u, 0u);
    wr32(sp + 0x10u, 0u);
    if (rd32(sp + 0x4u) == 0u) {
        goto l_8c04fd9c;
    }
    call_u(0x8c06e66eu, sp, r12, rd32(sp + 0x30u), 0u, 0u);
    ret = call_u(0x8c04f0ccu, sp, rd32(sp + 0x4u), 0u, 0u, 0u);
    wr32(sp + 0x8u, ret);
    if (ret != 0u) {
        goto l_8c04fd36;
    }
    alloc_fail(sp, rd32(sp + 0x4u), 0x97u);
    goto l_8c04ff08;

l_8c04fd36:
    ret = call_u(0x8c06e2e4u, sp, r12, rd32(sp + 0x8u), rd32(sp + 0x4u), 0u);
    if (ret == rd32(sp + 0x4u)) {
        goto l_8c04fd98;
    }
    anim_fail(sp, r8, 0x9au, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04fd98:
    wr32(sp + 0x4u, rd32(sp + 0x8u));

l_8c04fd9c:
    if (rd32(sp + 0x14u) == 0u) {
        goto l_8c04fe2c;
    }
    call_u(0x8c06e66eu, sp, r12, rd32(sp + 0x2cu), 0u, 0u);
    ret = call_u(0x8c04f0ccu, sp, rd32(sp + 0x14u), 0u, 0u, 0u);
    wr32(sp + 0x10u, ret);
    if (ret != 0u) {
        goto l_8c04fdee;
    }
    if (rd32(sp + 0x8u) != 0u) {
        call_u(0x8c04f102u, sp, rd32(sp + 0x8u), 0u, 0u, 0u);
    }
    alloc_fail(sp, rd32(sp + 0x14u), 0xa5u);
    goto l_8c04ff08;

l_8c04fdee:
    ret = call_u(0x8c06e2e4u, sp, r12, rd32(sp + 0x10u), rd32(sp + 0x14u), 0u);
    if (ret == rd32(sp + 0x14u)) {
        goto l_8c04fe2a;
    }
    anim_fail(sp, r8, 0xa8u, 0x8c0a05a0u, 7u, 0x8c0a05c4u);
    goto l_8c04ff08;

l_8c04fe2a:
    r9 = rd32(sp + 0x10u);

l_8c04fe2c:
    i = 0u;
    if (i >= rd32(rd32(sp + 0xcu))) {
        goto l_8c04fee2;
    }

l_8c04fe3a:
    r13 = rd32(rd32(sp + 0xcu) + 0x8u) + 20u * i;
    if (rd32(r13 + 0x4u) != 0u) {
        goto l_8c04fea0;
    }
    gptr = rd32(0x8c0a76e0u);
    if (gptr != 0u) {
        wr32(r13, call_u(gptr, sp, 0xcau, rd32(sp + 0x4u), 0u, 0u));
    }
    ret = call_u(0x8c068320u, sp, rd32(sp + 0x4u), 0u, 0u, 0u);
    wr32(sp + 0x4u, rd32(sp + 0x4u) + ret + 1u);
    goto l_8c04feb8;

l_8c04fea0:
    r8 = rd32(0x8c0a76e0u);
    sh4_set_r(8, r8);
    if (r8 != 0u) {
        wr32(r13, call_u(r8, sp, 0xc8u, r9, 0u, 0u));
    }
    ret = call_u(0x8c068320u, sp, r9, 0u, 0u, 0u);
    r9 = r9 + ret + 1u;

l_8c04feb8:
    j = 0u;
    if (j >= rd32(r13 + 0x8u)) {
        goto l_8c04fed8;
    }

l_8c04fec2:
    t1 = rd32(r13 + 0x10u);
    t2 = rd32(r13);
    t3 = rd32(t1 + 4u * j);
    wr32(t3, t2);
    j = j + 1u;
    if (j < rd32(r13 + 0x8u)) {
        goto l_8c04fec2;
    }

l_8c04fed8:
    i = i + 1u;
    if (i < rd32(rd32(sp + 0xcu))) {
        goto l_8c04fe3a;
    }

l_8c04fee2:
    if (rd32(sp + 0x10u) == 0u) {
        goto l_8c04feee;
    }
    call_u(0x8c04f102u, sp, rd32(sp + 0x10u), 0u, 0u, 0u);

l_8c04feee:
    if (rd32(sp + 0x8u) == 0u) {
        goto l_8c04fefa;
    }
    call_u(0x8c04f102u, sp, rd32(sp + 0x8u), 0u, 0u, 0u);

l_8c04fefa:
    call_u(0x8c0504fau, sp, rd32(sp + 0xcu), 0u, 0u, 0u);

l_8c04fefe:
    sh4_set_r(8, r8);
    call_u(0x8c06e298u, sp, r12, 0u, 0u, 0u);
    result = rd32(sp + 0x20u);
    goto l_8c04ff1e;

l_8c04ff08:
    if (r12 != 0u) {
        sh4_set_r(8, r8);
        call_u(0x8c06e298u, sp, r12, 0u, 0u, 0u);
    }
    if (rd32(sp + 0xcu) != 0u) {
        call_u(0x8c0504fau, sp, rd32(sp + 0xcu), 0u, 0u, 0u);
    }
    result = 0u;

l_8c04ff1e:
    sh4_set_r(8, r8_entry);
    return result;
}
