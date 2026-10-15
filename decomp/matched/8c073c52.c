#include "tc_rt.h"

static TcArgs mk_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return a;
}

u32 fn_8c073c52(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 7*4 - 0x28 */
    const u32 sp = 0x8cffdfbcu;
    const u32 p = param_1;
    TcArgs a;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r13 = 0u;
    u32 cur = 0u;
    u32 end = 0u;
    u32 count = 0u;
    u32 ret = 0u;
    u32 ret2 = 0u;
    u32 src = 0u;
    u32 dst = 0u;
    u32 cnt = 0u;
    u32 tag = 0u;
    u32 w = 0u;
    u32 w2 = 0u;
    f32 fb = 0.0f;

    wr32(sp + 0x00u, param_2);
    wr32(sp + 0x0cu, 0u);
    r10 = 0u;
    r11 = 0u;

    a = mk_args(rd32(sp + 0x00u), 0u, 0u);
    r9 = tc_call(0x8c04ead0u, &a);
    if (r9 == 0u) {
        return 0u;
    }

    end = rd32(0x8c0fc0bcu) + r9;
    wr32(sp + 0x04u, end);
    cur = r9;
    if (cur >= end) {
        goto L_2a;
    }

L_loop:
    tag = rd32(cur);
    cur = cur + 4u;
    w = rd32(cur);
    cur = cur + 4u;
    wr32(sp, w);
    if (tag == 0x53525053u) {
        goto L_srps;
    }
    if (tag == 0x53584554u) {
        goto L_texs;
    }
    goto L_next;

L_srps:
    count = rd32(cur);
    wr32(p, count);
    a = mk_args(count * 28u, 0u, 0u);
    ret = tc_call(0x8c04f0ccu, &a);
    wr32(p + 4u, ret);
    if (ret == 0u) {
        goto L_db8;
    }
    cnt = rd32(p);
    src = cur + 4u;
    dst = rd32(p + 4u);
    if ((s32)cnt <= 0) {
        goto L_next;
    }
    do {
        w = rd32(src);
        cnt = cnt - 1u;
        w2 = rd32(src + 4u);
        wr32(dst, w);
        wr32(dst + 4u, w2);
        w = rd32(src + 8u);
        w2 = rd32(src + 12u);
        wr32(dst + 8u, w);
        wr32(dst + 12u, w2);
        w = rd32(src + 16u);
        w2 = rd32(src + 20u);
        wr32(dst + 16u, w);
        wr32(dst + 20u, w2);
        w = rd32(src + 24u);
        src = src + 28u;
        wr32(dst + 24u, w);
        dst = dst + 28u;
    } while ((s32)cnt > 0);
    goto L_next;

L_texs:
    w = rd32(cur);
    r11 = cur + 4u;
    wr32(sp + 0x08u, w);

L_next:
    cur = cur + rd32(sp);
    end = rd32(sp + 0x04u);
    if (cur < end) {
        goto L_loop;
    }

L_2a:
    if (r11 == 0u) {
        goto L_da2;
    }
    r10 = rd32(p);
    r13 = rd32(p + 4u);
    if ((s32)r10 <= 0) {
        goto L_db4;
    }

L_d3a:
    if (rd32(r13) == 0xffffffffu) {
        goto L_d96;
    }
    a = mk_args(r11, rd32(sp + 0x08u), rd32(r13));
    ret = tc_call(0x8c073c30u, &a);
    a = mk_args(ret, 0u, 0u);
    ret2 = tc_call(0x8c05650eu, &a);
    wr32(r13, ret2);
    if (ret2 == 0u) {
        goto L_d96;
    }
    a = mk_args(sp + 0x10u, rd32(r13), 0u);
    (void)tc_call(0x8c05628cu, &a);

    fb = rdf32(r13 + 4u);
    fb = fb + rdf32(sp + 0x20u);
    wrf32(r13 + 4u, fb);
    fb = rdf32(r13 + 0x0cu);
    fb = fb + rdf32(sp + 0x20u);
    wrf32(r13 + 0x0cu, fb);
    fb = rdf32(r13 + 0x08u);
    fb = fb + rdf32(sp + 0x24u);
    wrf32(r13 + 0x08u, fb);
    fb = rdf32(r13 + 0x10u);
    fb = fb + rdf32(sp + 0x24u);
    wrf32(r13 + 0x10u, fb);

L_d96:
    r10 = r10 - 1u;
    r13 = r13 + 0x1cu;
    if ((s32)r10 > 0) {
        goto L_d3a;
    }
    goto L_db4;

L_da2:
    count = rd32(p);
    dst = rd32(p + 4u);
    if ((s32)count <= 0) {
        goto L_db4;
    }
    do {
        count = count - 1u;
        wr32(dst, r10);
        dst = dst + 28u;
    } while ((s32)count > 0);

L_db4:
    wr32(sp + 0x0cu, 1u);

L_db8:
    a = mk_args(r9, 0u, 0u);
    (void)tc_call(0x8c04f102u, &a);
    return rd32(sp + 0x0cu);
}
