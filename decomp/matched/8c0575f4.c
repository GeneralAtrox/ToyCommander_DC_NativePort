#include "tc_rt.h"

/* 0x8c0682e4: r4 = buffer (r13), r5 = string or value. */
static void emit_str(u32 buf, u32 str)
{
    TcArgs a = {0};

    a.r[0] = buf;
    a.r[1] = str;
    (void)tc_call(0x8c0682e4u, &a);
}

static u32 call_r4(u32 target, u32 r4v)
{
    TcArgs a = {0};

    a.r[0] = r4v;
    return tc_call(target, &a);
}

static u32 call_none(u32 target)
{
    TcArgs a = {0};

    return tc_call(target, &a);
}

void fn_8c0575f4(u32 param_1, s32 param_2)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r8-r13 and PR (caller values, not modelled)
       and reserves 12 bytes, so sp is the frame base: @(0,sp) = index, @(4,sp) = param_2. */
    const u32 sp = 0x8cffe000u - 40u;
    const u32 dst = 0x8c0df504u;
    const u32 idx = (u32)param_2 << 2;
    u32 i;
    u32 r9;
    u32 r0;
    u32 base;
    u32 v;

    wr32(sp + 4u, (u32)param_2);
    wr32(sp, idx);

    if (param_1 <= ((rd32(rd32(0x8c0fce60u) + idx) ^ 0x4c000000u) + rd32(0x8c0fceb0u + idx)) - 512u) {
        return;
    }

    /* 8c057628: overflow path. */
    wr32(sp + 8u, 0xffffffffu);
    wr32(sp - 4u, 0xffffffffu);
    {
        TcArgs a = {0};

        a.r[0] = param_1;
        a.s[0] = 0xffffffffu;
        (void)tc_call(0x8c04c06c, &a);
    }
    (void)call_r4(0x8c075258u, 0xff2020d0u);

    /* "Error: Overflow on " (19 chars + NUL) copied to the buffer. */
    for (i = 0u; i < 20u; i++) {
        wr8(dst + i, rd8(0x8c0a07b8u + i));
    }

    if (param_2 == 0) {
        emit_str(dst, 0x8c0a07ccu);
        r9 = rd32(rd32(0x8c0a77f0u) + 0x28u);
    } else if (param_2 == 1) {
        emit_str(dst, 0x8c0a07d4u);
        r9 = rd32(rd32(0x8c0a77f0u) + 0x34u);
    } else if (param_2 == 2) {
        emit_str(dst, 0x8c0a07e4u);
        r9 = rd32(rd32(0x8c0a77f0u) + 0x2cu);
    } else if (param_2 == 3) {
        emit_str(dst, 0x8c0a07f0u);
        r9 = rd32(rd32(0x8c0a77f0u) + 0x38u);
    } else if (param_2 == 4) {
        emit_str(dst, 0x8c0a0808u);
        r9 = rd32(rd32(0x8c0a77f0u) + 0x30u);
    } else {
        emit_str(dst, 0x8c0a0818u);
        r9 = 0u;
    }

    emit_str(dst, 0x8c0a0828u);
    r0 = call_r4(0x8c04ea84u, rd32(0x8c0fceb0u + rd32(sp)));
    emit_str(dst, r0);
    emit_str(dst, 0x8c0a084cu);
    r0 = call_r4(0x8c04ea84u, r9);
    emit_str(dst, r0);
    emit_str(dst, 0x8c0a0868u);
    r9 = call_r4(0x8c04f116u, 0x000e1000u);

    if (r9 == 0u) {
        emit_str(dst, 0x8c0a08f4u);
    } else {
        f32 fr3;
        f32 fr6;
        f32 fr7;

        fr3 = 1.0f;
        fr6 = rdf32(0x8c0fc430u);
        fr7 = rdf32(0x8c0fc434u);
        fr3 = -fr3;
        fr6 = fr6 + fr3;
        fr7 = fr7 + fr3;
        {
            TcArgs a = {0};

            a.r[0] = r9;
            a.fr[0] = 0.0f;
            a.fr[1] = 0.0f;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            (void)tc_call(0x8c05683eu, &a);
        }
        emit_str(dst, 0x8c0a086cu);
        emit_str(dst, 0x8c0a08ccu);
        wr32(sp - 4u, 0x000e1000u);
        wr32(sp - 8u, r9);
        wr32(sp - 12u, dst);
        wr32(sp - 16u, 0x8c0a08dcu);
        {
            TcArgs a = {0};

            a.r[0] = dst;
            a.r[1] = 0x8c0a08ccu;
            a.s[0] = 0x8c0a08dcu;
            a.s[1] = dst;
            a.s[2] = r9;
            a.s[3] = 0x000e1000u;
            (void)tc_call(0x8c06829cu, &a);
        }
    }

    /* 8c057816: copy the framebuffer/config words through the global pointers. */
    v = rd32(rd32(0x8c0fce60u) + 8u);
    wr32(0x8c0fce08u, v);
    wr32(0x8c0fce08u, v ^ 0x4c000000u);
    wr32(0x8c0fce04u, rd32(rd32(0x8c0fce60u)) ^ 0x4c000000u);
    v = rd32(rd32(0x8c0fce60u) + 0x10u);
    wr32(0x8c0fce0cu, v);
    wr32(0x8c0fce0cu, v ^ 0x4c000000u);

    if (rd32(rd32(0x8c0a77f0u) + 0x34u) != 0u) {
        v = rd32(rd32(0x8c0fce60u) + 4u);
        wr32(0x8c0fce10u, v);
        wr32(0x8c0fce10u, v ^ 0x4c000000u);
    }
    if (rd32(rd32(0x8c0a77f0u) + 0x38u) != 0u) {
        v = rd32(rd32(0x8c0fce60u) + 0xcu);
        wr32(0x8c0fce14u, v);
        wr32(0x8c0fce14u, v ^ 0x4c000000u);
    }

    {
        u32 r14 = rd32(0x8c0fce04u);
        TcArgs a = {0};

        wr32(0x8c1128a8u, 0x8c0fce04u);
        a.r[2] = 639u;
        a.r[3] = 479u;
        (void)tc_call(0x8c058466u, &a);

        wr32(rd32(0x8c1128a8u), r14);
    }

    base = rd32(0x8c0fce60u);
    wr32(base + 8u, (rd32(base + 8u) & 0xfc000000u) | (rd32(0x8c0fce08u) & 0x03ffffffu));

    base = rd32(0x8c0fce60u);
    wr32(base, (rd32(base) & 0xfc000000u) | (rd32(0x8c0fce04u) & 0x03ffffffu));

    base = rd32(0x8c0fce60u);
    wr32(base + 0x10u, (rd32(base + 0x10u) & 0xfc000000u) | (rd32(0x8c0fce0cu) & 0x03ffffffu));

    if (rd32(rd32(0x8c0a77f0u) + 0x34u) != 0u) {
        base = rd32(0x8c0fce60u);
        wr32(base + 4u, (rd32(base + 4u) & 0xfc000000u) | (rd32(0x8c0fce10u) & 0x03ffffffu));
    }
    if (rd32(rd32(0x8c0a77f0u) + 0x38u) != 0u) {
        base = rd32(0x8c0fce60u);
        wr32(base + 0xcu, (rd32(base + 0xcu) & 0xfc000000u) | (rd32(0x8c0fce14u) & 0x03ffffffu));
    }

    (void)call_r4(0x8c06c444u, 0x8c0fce60u);
    (void)call_r4(0x8c06cc48u, 1u);
    (void)call_none(0x8c06c090u);
    (void)call_r4(0x8c06ca60u, 0x8c0a79d4u);
    wr8(0x8c0a787cu, (u8)0);

    do {
        (void)call_none(0x8c04f1feu);
        r0 = call_r4(0x8c081370u, 0xffffffffu);
    } while (r0 != 0u);

    /* 8c05792a: the original never leaves this loop. */
    for (;;) {
        TcArgs a = {0};

        a.r[0] = rd32(0x8c0dfc74u);
        a.r[1] = dst;
        (void)tc_call(0x8c0580b8u, &a);
    }
}
