#include "tc_rt.h"

/* Calls a callee. sp is r15 at the call: the callee's stack words s[0..7] are the guest words at sp+0..sp+28. */
static u32 call_any(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    TcArgs a = { { r4, r5, r6, r7 },
                 { fr4, fr5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    u32 i;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    return tc_call(target, &a);
}

u32 fn_8c080098(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7, u32 param_6, f32 param_fr4, f32 param_fr5)
{
    u32 A = (u32)param_r4;
    u32 B = (u32)param_r5;
    u32 C = (u32)param_r6;
    u32 D = param_r7;
    u32 P6 = param_6;
    f32 F4 = param_fr4;
    f32 F5 = param_fr5;
    u32 S = 0x8cffdfc0u;
    u32 flags = 0u;
    u32 t;
    f32 g;
    f32 fr2;
    f32 fr3;

    wrf32(S + 4u, F4);
    wrf32(S, F5);
    t = call_any(0x8c07f17cu, S, D, B, C, D, F4, F5);
    if (t != 0u) {
        flags = 0x3fu;
    } else {
        t = call_any(0x8c07f17cu, S, D, B, C, D, F4, F5);
        if (t != 0u) {
            flags = 0x3fu;
        }
    }

    if (flags == 0u) {
        wr32(S + 0x20u, B + 0xcu);
        t = call_any(0x8c0805a0u, S, B, B + 0xcu, D, P6, F4, F5);
        if (t != 0u) flags |= 0x3u;

        wr32(S + 0x8u, B + 0x18u);
        t = call_any(0x8c0805a0u, S, B + 0xcu, B + 0x18u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x11u;

        wr32(S + 0x1cu, B + 0x24u);
        t = call_any(0x8c0805a0u, S, B + 0x18u, B + 0x24u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x9u;

        t = call_any(0x8c0805a0u, S, B + 0x24u, B, D, P6, F4, F5);
        if (t != 0u) flags |= 0x5u;

        wr32(S + 0x18u, B + 0x3cu);
        wr32(S + 0x14u, B + 0x30u);
        t = call_any(0x8c0805a0u, S, B + 0x30u, B + 0x3cu, D, P6, F4, F5);
        if (t != 0u) flags |= 0x22u;

        wr32(S + 0x10u, B + 0x48u);
        t = call_any(0x8c0805a0u, S, B + 0x3cu, B + 0x48u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x30u;

        wr32(S + 0xcu, B + 0x54u);
        t = call_any(0x8c0805a0u, S, B + 0x48u, B + 0x54u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x28u;

        t = call_any(0x8c0805a0u, S, B + 0x54u, B + 0x30u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x24u;

        t = call_any(0x8c0805a0u, S, B, B + 0x30u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x6u;

        t = call_any(0x8c0805a0u, S, B + 0xcu, B + 0x3cu, D, P6, F4, F5);
        if (t != 0u) flags |= 0x12u;

        t = call_any(0x8c0805a0u, S, B + 0x18u, B + 0x48u, D, P6, F4, F5);
        if (t != 0u) flags |= 0x18u;

        t = call_any(0x8c0805a0u, S, B + 0x24u, B + 0x54u, D, P6, F4, F5);
        if (t != 0u) flags |= 0xcu;

        /* bit 0 */
        if ((flags & 0x1u) == 0u) {
            wr32(S - 4u, 0u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C);
                t = call_any(0x8c092b08u, S - 12u, B, B + 0xcu, B + 0x18u, B + 0x24u, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C);
                    t = call_any(0x8c092b08u, S - 12u, B, B + 0xcu, B + 0x18u, B + 0x24u, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x1u;
        }

        /* bit 1 */
        if ((flags & 0x2u) == 0u) {
            wr32(S - 4u, 1u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C + 0xcu);
                t = call_any(0x8c092b08u, S - 12u, B + 0x30u, B + 0x3cu, B + 0xcu, B, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C + 0xcu);
                    t = call_any(0x8c092b08u, S - 12u, B + 0x30u, B + 0x3cu, B + 0xcu, B, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x2u;
        }

        /* bit 2 */
        if ((flags & 0x4u) == 0u) {
            wr32(S - 4u, 2u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C + 0x18u);
                t = call_any(0x8c092b08u, S - 12u, B + 0x30u, B, B + 0x24u, B + 0x54u, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C + 0x18u);
                    t = call_any(0x8c092b08u, S - 12u, B + 0x30u, B, B + 0x24u, B + 0x54u, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x4u;
        }

        /* bit 3 */
        if ((flags & 0x8u) == 0u) {
            wr32(S - 4u, 3u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C + 0x24u);
                t = call_any(0x8c092b08u, S - 12u, B + 0x24u, B + 0x18u, B + 0x48u, B + 0x54u, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C + 0x24u);
                    t = call_any(0x8c092b08u, S - 12u, B + 0x24u, B + 0x18u, B + 0x48u, B + 0x54u, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x8u;
        }

        /* bit 4 */
        if ((flags & 0x10u) == 0u) {
            wr32(S - 4u, 4u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C + 0x30u);
                t = call_any(0x8c092b08u, S - 12u, B + 0xcu, B + 0x3cu, B + 0x48u, B + 0x18u, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C + 0x30u);
                    t = call_any(0x8c092b08u, S - 12u, B + 0xcu, B + 0x3cu, B + 0x48u, B + 0x18u, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x10u;
        }

        /* bit 5 */
        if ((flags & 0x20u) == 0u) {
            wr32(S - 4u, 5u);
            t = call_any(0x8c07f4b8u, S - 4u, D, P6, B, C, F4, F5);
            if (t == 0u) {
                wr32(S - 4u, P6);
                wr32(S - 8u, D);
                wr32(S - 12u, C + 0x3cu);
                t = call_any(0x8c092b08u, S - 12u, B + 0x54u, B + 0x48u, B + 0x3cu, B + 0x30u, F4, F5);
                if (t == 0u) {
                    wr32(S - 4u, D);
                    wr32(S - 8u, P6);
                    wr32(S - 12u, C + 0x3cu);
                    t = call_any(0x8c092b08u, S - 12u, B + 0x54u, B + 0x48u, B + 0x3cu, B + 0x30u, F5, F5);
                }
            }
            if (t != 0u) flags |= 0x20u;
        }
    }

    if (flags != 0u) {
        g = rdf32(0x8c0a0ee4u);
        fr3 = -g;
        wrf32(A + 0x18u, fr3);

        if ((flags & 0x1u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 0u, F4, F5);
        }
        if ((flags & 0x2u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 1u, F4, F5);
        }
        if ((flags & 0x4u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 2u, F4, F5);
        }
        if ((flags & 0x8u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 3u, F4, F5);
        }
        if ((flags & 0x10u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 4u, F4, F5);
        }
        if ((flags & 0x20u) != 0u) {
            wr32(S - 4u, P6);
            wr32(S - 8u, D);
            (void)call_any(0x8c093040u, S - 8u, A, B, C, 5u, F4, F5);
        }

        fr2 = rdf32(A + 0x18u);
        g = rdf32(0x8c0a0ee4u);
        fr3 = -g;
        if (fr2 == fr3) {
            wrf32(A + 0x18u, 0.0f);
        } else {
            (void)call_any(0x8c07f9acu, S, A, B, D, P6, F4, F5);
        }
    }

    return (flags != 0u) ? 1u : 0u;
}
