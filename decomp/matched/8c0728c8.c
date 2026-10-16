#include "tc_rt.h"

/* Calls a guest function with r4..r7 set and fr4 set (fr4 is the only float argument used here). */
static u32 call4(u32 target, u32 a0, u32 a1, u32 a2, u32 a3, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = a3;
    for (i = 0; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    a.fr[0] = fr4;
    return tc_call(target, &a);
}

/* Calls a guest function with r4..r6 set (the callee takes three integer arguments). */
static u32 call3(u32 target, u32 a0, u32 a1, u32 a2, f32 fr4)
{
    return call4(target, a0, a1, a2, 0u, fr4);
}

void fn_8c0728c8(u32 param_1, s32 param_2, s32 param_3, f32 param_fr4)
{
    u32 F;      /* r15 after the prologue: frame base */
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r13;
    u32 p;
    u32 n;
    u32 t;
    u32 w;
    u32 ret;
    u32 uflag;
    u32 r5v;
    u32 r6v;
    u32 r12;
    s32 cnt;

    F = 0x8cffdfb8u;
    r11 = param_1;
    r10 = (u32)rd16(r11);
    r11 = r11 + 4u;
    t = (u32)rd16(r11);
    r9 = (u32)param_2 + 8u;
    wr32(F + 8u, (u32)param_3);
    r12 = 0u;
    n = rd32(0x8c0fc390u);
    r10 = (r10 << 4) + n;
    t = t << 4;
    n = n + t;
    wr32(F + 0u, n);
    wr32(F + 4u, 1u);
    cnt = param_3 - 2;

    for (;;) {
        wr32(F + 8u, (u32)cnt);
        if (cnt <= 0) {
            return;
        }

        /* 908 */
        r11 = r11 + 4u;
        uflag = rd32(F + 4u) ^ 1u;
        wr32(F + 4u, uflag);
        r12 = (u32)((s32)r12 >> 1);
        r13 = r10;
        t = (u32)rd16(r11);
        r9 = r9 + 8u;
        n = (t << 4) + rd32(0x8c0fc390u);
        r10 = rd32(F + 0u);
        wr32(F + 0u, n);
        ret = call4(rd32(0x8c0fc3f0u), uflag, r13, r10, n, param_fr4);
        if (ret != 0u) {
            cnt = (s32)rd32(F + 8u) - 1;
            continue;
        }

        if (r12 == 0u) {
            p = r11 - 8u;
            w = (u32)rd16(p + 2u);
            (void)call3(rd32(0x8c1127e4u), F + 0x24u, r9 - 16u,
                        rd32(0x8c0fc394u) + 12u * w, param_fr4);
            w = (u32)rd16(p + 2u);
            t = (u32)rd16(p);
            (void)call3(rd32(0x8c0fc3ecu), F + 0x0cu,
                        rd32(0x8c0fc38cu) + 12u * t,
                        rd32(0x8c0fc394u) + 12u * w, param_fr4);
        }

        /* 994 */
        (void)call4(0x8c0757c8u, r13, F + 0x0cu, 0u, 0u, param_fr4);

        r13 = r11 - 4u;
        w = (u32)rd16(r13 + 2u);
        (void)call3(rd32(0x8c1127e4u), F + 0x24u, r9 - 8u,
                    rd32(0x8c0fc394u) + 12u * w, param_fr4);
        w = (u32)rd16(r13 + 2u);
        t = (u32)rd16(r13);
        (void)call3(rd32(0x8c0fc3ecu), F + 0x0cu,
                    rd32(0x8c0fc38cu) + 12u * t,
                    rd32(0x8c0fc394u) + 12u * w, param_fr4);
        (void)call4(0x8c0757c8u, r10, F + 0x0cu, 0u, 0u, param_fr4);
        r12 = 2u;

        /* 9fe: inner do-while */
        for (;;) {
            w = (u32)rd16(r11 + 2u);
            (void)call3(rd32(0x8c1127e4u), F + 0x24u, r9,
                        rd32(0x8c0fc394u) + 12u * w, param_fr4);
            w = (u32)rd16(r11 + 2u);
            t = (u32)rd16(r11);
            (void)call3(rd32(0x8c0fc3ecu), F + 0x0cu,
                        rd32(0x8c0fc38cu) + 12u * t,
                        rd32(0x8c0fc394u) + 12u * w, param_fr4);
            (void)call4(0x8c0757c8u, rd32(F + 0u), F + 0x0cu, 0u, 0u, param_fr4);

            cnt = (s32)rd32(F + 8u) - 1;
            wr32(F + 8u, (u32)cnt);
            if (cnt == 0) {
                wr32(sh4_r(14) - 0x40u, 0xf0000000u);
                return;
            }

            /* a6e */
            r11 = r11 + 4u;
            uflag = rd32(F + 4u) ^ 1u;
            wr32(F + 4u, uflag);
            r5v = r10;
            r9 = r9 + 8u;
            t = (u32)rd16(r11);
            n = (t << 4) + rd32(0x8c0fc390u);
            r10 = rd32(F + 0u);
            r6v = r10;
            wr32(F + 0u, n);
            ret = call4(rd32(0x8c0fc3f0u), uflag, r5v, r6v, n, param_fr4);
            if (ret == 0u) {
                continue;
            }
            /* a9a */
            wr32(sh4_r(14) - 0x40u, 0xf0000000u);
            break;
        }

        /* aa4 */
        cnt = (s32)rd32(F + 8u) - 1;
    }
}
