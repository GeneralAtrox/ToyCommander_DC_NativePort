#include "tc_rt.h"

/* Callee wrappers. The frame base is the original's r15 in its body (entry r15 0x8cffe000 minus the
 * six pushes and the 0x40 local area). Stack words are passed as s[0..7]. */

static void call_copy(u32 frame, u32 dst, u32 src, u32 n)
{
    TcArgs a;
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a.r[i] = 0u;
        a.rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(frame + 4u * i);
    }
    a.r[0] = dst;
    a.r[1] = src;
    a.r[2] = n;
    (void)tc_call(0x8c08ed94u, &a);
}

static u32 call_67d18(u32 frame, u32 r0v, u32 r1v)
{
    TcArgs a;
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a.r[i] = 0u;
        a.rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(frame + 4u * i);
    }
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    return tc_call(0x8c067d18u, &a);
}

static void call_ea28(u32 frame, u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs a;
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a.r[i] = 0u;
        a.rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(frame + 4u * i);
    }
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    (void)tc_call(0x8c08ea28u, &a);
}

u32 fn_8c08e6ea(s32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
    u32 P = (u32)param_1;
    u32 r12 = (u32)param_3;
    u32 r11 = (u32)param_4;
    u32 c = param_2 & 0xffu;
    u32 L = 0x8cffdfa8u;
    u32 B;
    u32 Cb;
    u32 Db;
    u32 idx;
    u32 t;
    u32 ret;
    u32 v;
    u32 f;
    u32 x;
    u32 r6v;
    u32 r7v;

    if (c >= 0x30u && c <= 0x39u) {
        return 1u;
    }
    if ((s32)r11 < 1) {
        return 1u;
    }

    if (param_2 == 0x5453494cu || param_2 == 0x6c727473u ||
        param_2 == 0x6c726468u || param_2 == 0x20636572u) {
        if (param_2 == 0x5453494cu) {
            r11 = r11 - 4u;
            r12 = r12 + 4u;
        }
        call_ea28(L, P, r12, r11);
        return 0u;
    }

    if (param_2 == 0x68697661u) {
        /* 0x8c08e7b0 */
        call_copy(L, L + 8u, r12, 0x38u);
        x = rd32(L + 8u);
        wr32(P + 0x74u, x);
        x = rd32(L + 0xcu);
        wr32(P + 0x78u, x);
        x = rd32(L + 0x10u);
        wr32(P + 0x7cu, x);
        x = rd32(L + 0x14u);
        wr32(P + 0x80u, x);
        x = rd32(L + 0x18u);
        wr32(P + 0x84u, x);
        wr32(P + 0x68u, x);
        x = rd32(L + 0x1cu);
        wr32(P + 0x88u, x);
        x = rd32(L + 0x20u);
        wr32(P + 0x8cu, x);
        wr32(P + 4u, x);
        x = rd32(L + 0x24u);
        wr32(P + 0x90u, x);
        x = rd32(L + 0x28u);
        wr32(P + 0x94u, x);
        x = rd32(L + 0x2cu);
        wr32(P + 0x98u, x);
        wr32(P + 0xccu, 0u);
        if ((rd32(P + 0x80u) & 0x10u) == 0u) {
            wr32(P + 0xacu, 0u);
            return 1u;
        }
        return 0u;
    }

    if (param_2 == 0x68727473u) {
        /* 0x8c08e802 */
        call_copy(L, L, r12, 0x40u);
        idx = rd32(P + 0xccu);
        B = P + 0xd0u + idx * 0x70u;
        wr32(B + 0x58u, rd32(L + 0x14u));
        wr32(B + 0x54u, rd32(L + 0x18u));
        wr32(B + 0x50u, rd32(L + 0x2cu));
        wr32(B + 0x10u, rd32(L + 0x20u));
        wr32(B + 4u, rd32(P + 0xccu));
        wr32(B + 0x40u, P);
        if (P != 0u) {
            wr32(B + 0x44u, rd32(P + 0xc0u));
        }
        r6v = rd32(L);
        if (r6v == 0x73646976u) {
            wr32(B + 0x68u, r6v);
            wr32(B + 0x6cu, rd32(L + 4u));
            wr32(B + 0x54u, rd32(L + 0x18u));
            wr32(B + 0x58u, rd32(L + 0x14u));
            if (rd32(L + 0x18u) < 1000000u) {
                ret = call_67d18(L, rd32(L + 0x18u), 1000000u);
                wr32(L + 0x18u, 1000000u);
                r7v = ret * rd32(L + 0x14u);
                wr32(L + 0x14u, r7v);
            }
            if (rd32(L + 0x14u) > 1u) {
                wr32(L + 0x14u, rd32(L + 0x14u) - 1u);
            }
            ret = call_67d18(L, rd32(L + 0x14u), rd32(L + 0x18u));
            wr32(P + 0xbcu, ret);
            wr32(B + 8u, ret);
            if (rd32(P + 0xb8u) == 0xffffffffu) {
                wr32(P + 0xb8u, rd32(P + 0xccu));
            }
            wr32(B, 2u);
            wr32(P + 0xccu, rd32(P + 0xccu) + 1u);
            return 0u;
        }
        if (r6v == 0x73647561u) {
            if (rd32(L + 4u) != 0u) {
                return 0u;
            }
            if (rd32(P + 0xb4u) == 0xffffffffu) {
                wr32(P + 0xb4u, rd32(P + 0xccu));
            }
            wr32(B, 1u);
        }
        wr32(P + 0xccu, rd32(P + 0xccu) + 1u);
        return 0u;
    }

    if (param_2 == 0x66727473u) {
        /* 0x8c08e8fc */
        idx = rd32(P + 0xccu);
        Cb = P + 0xd0u + (idx - 1u) * 0x70u;
        t = rd32(Cb);
        if (t == 2u) {
            /* 0x8c08e918 */
            call_copy(L, L + 0x14u, r12, 0x2cu);
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            wr16(Cb + 0x30u, (u16)rd32(L + 0x18u));
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            wr16(Cb + 0x32u, (u16)rd32(L + 0x1cu));
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            wr16(Cb + 0x34u, rd16(L + 0x22u));
            f = (rd32(L + 0x24u) != 0u) ? 1u : 0u;
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            wr32(Cb + 0x2cu, f);
            v = rd32(L + 0x24u);
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            if (v == 0u) {
                wr32(Cb + 0x38u, 0x20424944u);
            } else {
                wr32(Cb + 0x38u, v);
            }
            return 0u;
        }
        if (t == 1u) {
            /* 0x8c08e9a2 */
            call_copy(L, L + 0x2cu, r12, 0x14u);
            idx = rd32(P + 0xccu);
            Db = P + 0xd0u + (idx - 1u) * 0x70u + 0x2cu;
            wr16(Db + 0x12u, rd16(L + 0x3eu));
            wr16(Db + 0xeu, rd16(L + 0x3au));
            wr16(Db, rd16(L + 0x2cu));
            idx = rd32(P + 0xccu);
            Cb = P + 0xd0u + (idx - 1u) * 0x70u;
            v = rd32(L + 0x30u);
            wr32(Cb + 8u, v);
            wr32(Db + 4u, v);
            wr16(Db + 2u, rd16(L + 0x2eu));
            wr32(Db + 8u, rd32(L + 0x34u));
            return 0u;
        }
        return 0u;
    }

    if (param_2 == 0x78646469u || param_2 == 0x31786469u) {
        return 1u;
    }

    if (param_2 == 0x6e727473u) {
        /* 0x8c08e9f6 */
        idx = rd32(P + 0xccu);
        Cb = P + 0xd0u + (idx - 1u) * 0x70u;
        call_copy(L, Cb + 0x14u, r12, 0x18u);
        return 0u;
    }

    return 0u;
}
