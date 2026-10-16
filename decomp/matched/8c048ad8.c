#include "tc_rt.h"

static u32 call_u32_r4(u32 target, u32 fp, u32 a0)
{
    TcArgs args = {0};
    u32 i;
    args.r[0] = a0;
    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(fp + 4u * i);
    }
    return tc_call(target, &args);
}

static f32 callf_u32_r4(u32 target, u32 fp, u32 a0)
{
    TcArgs args = {0};
    u32 i;
    args.r[0] = a0;
    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(fp + 4u * i);
    }
    return tc_callf(target, &args);
}

u32 fn_8c048ad8(u32 param_1, s32 param_2, u32 param_3)
{
    u32 fp = 0x8cffdfe0u;
    u32 base;
    u32 tbl;
    u32 r12v;
    u32 cur;
    u32 c;
    u32 a;
    u32 r3v;
    s32 op;
    u32 res;
    u32 x;
    u32 dst;
    u32 t0;
    u32 t1;

    wr32(fp + 12u, param_3);
    wr32(fp + 8u, param_1);
    wr32(fp + 4u, (u32)param_2);
    base = rd32(0x8c0c78a0u);
    (void)rd32(base + 332u);
    tbl = rd32(base + 336u);
    wr32(fp, tbl);
    r12v = rd32(tbl + ((((u32)param_2) - 1u) << 2));

    for (;;) {
        cur = fp + 12u;
        c = rd32(cur);
        a = (c + 1u) & 0xFFFFFFFEu;
        wr32(cur, a);
        r3v = rd32(cur);
        wr32(cur, r3v + 2u);
        op = (s16)rd16(a);

        if (op == 0x107) {
            return 0u;
        }
        if (op == 0x108) {
            (void)call_u32_r4(0x8c048914u, fp, cur);
            continue;
        }
        if (op == 0x10b) {
            (void)callf_u32_r4(0x8c0489a8u, fp, cur);
            continue;
        }
        if (op == 0x109) {
            res = call_u32_r4(0x8c048914u, fp, cur);
            dst = rd32(fp + 8u);
            x = call_u32_r4(0x8c018bd0u, fp, res);

            t1 = rd32(x + 4u);
            t0 = rd32(x + 0u);
            wr32(dst + 0u, t0);
            wr32(dst + 4u, t1);
            t1 = rd32(x + 12u);
            t0 = rd32(x + 8u);
            wr32(dst + 8u, t0);
            wr32(dst + 12u, t1);
            t1 = rd32(x + 20u);
            t0 = rd32(x + 16u);
            wr32(dst + 16u, t0);
            wr32(dst + 20u, t1);
            t1 = rd32(x + 28u);
            t0 = rd32(x + 24u);
            wr32(dst + 24u, t0);
            wr32(dst + 28u, t1);
            t1 = rd32(x + 36u);
            t0 = rd32(x + 32u);
            wr32(dst + 32u, t0);
            wr32(dst + 36u, t1);
            t1 = rd32(x + 44u);
            t0 = rd32(x + 40u);
            wr32(dst + 40u, t0);
            wr32(dst + 44u, t1);
            return rd32(cur);
        }
        if (op == 0x10a) {
            res = call_u32_r4(0x8c048914u, fp, cur);
            wr32(cur, res + r12v);
            continue;
        }
        return 0u;
    }
}
