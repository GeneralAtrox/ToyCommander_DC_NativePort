#include "tc_rt.h"

/* Entry of a 40-byte-stride table: base + 40 * i */
static u32 tbl(u32 base, u32 i)
{
    return base + i * 40u;
}

static u32 call_plain(u32 target)
{
    TcArgs a = {{0}};
    return tc_call(target, &a);
}

static u32 call_r4(u32 target, u32 r4v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    return tc_call(target, &a);
}

static u32 call_r4r5(u32 target, u32 r4v, u32 r5v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    return tc_call(target, &a);
}

static u32 call_r4to7(u32 target, u32 r4v, u32 r5v, u32 r6v, u32 r7v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    a.r[3] = r7v;
    return tc_call(target, &a);
}

/* callee that takes its inputs in r0 and r1 */
static void call_r0r1(u32 target, u32 r0v, u32 r1v)
{
    TcArgs a = {{0}};
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    (void)tc_call(target, &a);
}

static void call_482c0(u32 r4v, u32 r5v, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    (void)tc_call(0x8c0482c0u, &a);
}

s32 fn_8c0253f8(s32 param_2)
{
    u32 p = (u32)param_2;
    u32 sp = 0x8cffdfecu; /* r15 after the prologue */
    u32 i;
    u32 j;
    u32 a;
    u32 b;
    u32 k;
    u32 r;
    u32 v;
    u32 r5v;
    u32 r4v;

    wr32(sp + 0xcu, p);

    switch (p) {
    case 0u:
    case 1u:
    case 2u:
    case 3u:
        if (rd32(tbl(0x8c0a6050u, p)) == 3u) {
            if (rd32(tbl(0x8c0a605cu, p)) == 0u) {
                return -1;
            }
            return (s32)(rd32(tbl(0x8c0a604cu, p)) + 1u);
        }
        return 0;

    case 4u:
        return (s32)rd32(0x8c0a5ac4u);

    case 5u:
    case 6u:
    case 7u:
    case 8u:
        return (s32)rd32(tbl(0x8c0a6048u, p - 5u));

    case 9u:
    case 10u:
    case 11u:
    case 12u:
        if (rd32(0x8c0a5ac4u) != 0u) {
            wr32(sp + 8u, 0u);
            i = 0u;
            while (i < 4u) {
                if (rd32(tbl(0x8c0a6050u, i)) == 3u && rd32(tbl(0x8c0a6048u, i)) == p - 9u) {
                    return 1;
                }
                i = i + 1u;
                wr32(sp + 8u, i);
            }
        }
        return 0;

    case 13u:
        wr32(0x8c0a5ac4u, 0u);
        wr32(sp + 8u, 0u);
        i = 0u;
        while (i < 4u) {
            wr32(tbl(0x8c0a6050u, i), 0u);
            wr32(tbl(0x8c0a6048u, i), i);
            wr32(tbl(0x8c0a605cu, i), 1u);
            wr32(tbl(0x8c0a6064u, i), 0u);
            wr32(tbl(0x8c0a6068u, i), 1u);
            if (rd32(0x8c0a72d4u) != 0x8c0d5904u + 620u * i) {
                wr32(0x8c0d5904u + 620u * i, rd32(0x8c0d5904u + 620u * i) & 0xfffffffeu);
            }
            i = i + 1u;
            wr32(sp + 8u, i);
        }
        return 0;

    case 14u:
        return (s32)call_r4(0x8c024744u, rd32(0x8c0a6020u));

    case 15u:
        if (rd32(0x8c0a5adcu) != 0u) {
            v = rd32(0x8c0a5adcu);
            call_482c0(rd32(0x8c0d35dcu + 4u * v), 0u, 240.0f, 110.0f, 610.0f, 395.0f, 0.7f);
        }
        return 0;

    case 16u:
        if (rd32(0x8c0a5adcu) != 0u) {
            wrf32(0x8c0a5b38u, 0.0f);
            r5v = 0u;
            if (rd32(0x8c0a5aecu) == 0u) {
                r = call_r4r5(0x8c029f4eu, rd32(0x8c0a5e58u), rd32(0x8c0a5e54u));
                if ((s32)r > 2) {
                    r5v = 1u;
                }
            }
            v = rd32(0x8c0a5adcu);
            call_482c0(rd32(0x8c0d35dcu + 4u * v), r5v, 240.0f, 150.0f, 610.0f, 395.0f, 0.7f);
        }
        return 0;

    case 17u:
        return (s32)rd32(0x8c0a5ac8u);

    case 18u:
        if (rd32(0x8c0a6010u) == 0u) {
            wr32(0x8c0a600cu, 0u);
            wr32(0x8c0a6008u, 0u);
            (void)call_r4(0x8c022548u, 0u);
        }
        (void)call_plain(0x8c0284b0u);
        wr32(0x8c0a6014u, 0u);
        wr32(0x8c0a6018u, 0u);
        (void)call_r4(0x8c03d84cu, 0u);
        wr32(0x8c0a6000u, 0u);
        wr32(0x8c0a5ff8u, 0u);
        wr32(0x8c0a6004u, 1u);
        wr32(0x8c0a5ffcu, 1u);
        (void)call_plain(0x8c03e478u);
        (void)call_plain(0x8c018f42u);
        wr32(0x8c0a601cu, 0u);
        wr32(0x8c0a6020u, 0u);
        wr32(0x8c0a602cu, 0x69u);
        wr32(0x8c0a6030u, 0x69u);
        wr32(0x8c0a4140u, 0u);
        wr32(0x8c0a413cu, 0u);
        wr32(0x8c0a4138u, 0u);
        if (rd32(0x8c0a6028u) != 0u) {
            r4v = rd32(0x8c0a6030u);
        } else {
            f32 x;
            x = (f32)(s32)rd32(0x8c0a6030u);
            x = x * 1.0f;
            r4v = (u32)sh4_ftrc(x);
        }
        (void)call_r4(0x8c04a8b4u, r4v);
        (void)call_r4(0x8c04bfb2u, rd32(0x8c0a6038u));
        return 0;

    case 19u:
        (void)call_r4(0x8c04bfb2u, rd32(0x8c0a6038u));
        return 0;

    case 20u:
        return (s32)call_r4r5(0x8c02309au, rd32(0x8c0a5e58u), rd32(0x8c0a5e54u));

    case 21u:
        return (s32)(rd32(0x8c0a5ad0u) + 1u);

    case 22u:
        return (s32)rd32(0x8c0a5accu);

    case 23u:
        return (s32)rd32(0x8c0a5aecu);

    case 24u:
        return (s32)rd32(0x8c0a5af0u);

    case 25u:
        a = rd32(0x8c0a5e5cu);
        b = rd32(0x8c0a5af0u);
        wr8(0x8c0c9064u + 80u * a + 4u * b, rd8(0x8c0a61a8u));
        a = rd32(0x8c0a5e5cu);
        b = rd32(0x8c0a5af0u);
        wr8(0x8c0c9064u + 80u * a + 4u * b + 1u, rd8(0x8c0a61a9u));
        a = rd32(0x8c0a5e5cu);
        b = rd32(0x8c0a5af0u);
        wr8(0x8c0c9064u + 80u * a + 4u * b + 2u, rd8(0x8c0a61aau));
        a = rd32(0x8c0a5e5cu);
        b = rd32(0x8c0a5af0u);
        wr8(0x8c0c9064u + 80u * a + 4u * b + 3u, (u8)0);
        return 0;

    case 26u:
        if ((s32)rd32(0x8c0a7298u) >= 0 && (s32)rd32(0x8c0a729cu) >= 0) {
            r = call_r4to7(0x8c022562u, rd32(0x8c0a7298u),
                           0x8c0d3f60u + 16u * rd32(0x8c0a729cu), 0u, 0u);
            wr32(sp + 4u, r);
            if (r != 0u) {
                j = rd32(0x8c0a729cu);
                wr32(sp + 0u, j);
                while (!((s32)j >= (s32)rd32(0x8c0a72a0u))) {
                    call_r0r1(0x8c067e88u, 0x8c0d3f60u + 16u * j, 0x8c0d3f60u + 16u * (j + 1u));
                    j = j + 1u;
                    wr32(sp + 0u, j);
                }
                k = rd32(0x8c0a72a0u);
                wr32(0x8c0a72a0u, k - 1u);
            }
        }
        return 0;

    case 27u:
        call_r0r1(0x8c067e88u, 0x8c0a72a4u, 0x8c0a61a8u);
        (void)call_plain(0x8c03354cu);
        return 0;

    case 28u:
        if (call_plain(0x8c032dd4u) != 0u) {
            return 1;
        }
        (void)call_plain(0x8c033514u);
        return 0;

    case 29u:
        if (call_plain(0x8c03280eu) != 0u) {
            return 1;
        }
        (void)call_plain(0x8c033506u);
        return 0;

    case 30u:
        if (call_plain(0x8c03280eu) != 0u) {
            if (call_plain(0x8c032dd4u) != 0u) {
                return 1;
            }
        }
        (void)call_plain(0x8c0335f2u);
        return 0;

    case 31u:
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x10000000u);
        return 0;

    case 32u:
    case 33u:
    case 34u:
    case 35u:
    case 36u:
    case 37u:
    case 38u:
    case 39u:
        wr32(0x8c0a5af4u, p - 0x20u);
        wr32(0x8c0a5af8u, 0u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        return 0;

    case 40u:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 0u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        return 0;

    case 41u:
    case 42u:
    case 43u:
    case 44u:
    case 45u:
    case 46u:
    case 47u:
        if (rd32(0x8c0a5e54u) == 7u) {
            wr32(0x8c0a5af4u, 7u);
            wr32(0x8c0a5af8u, 2u);
        } else {
            wr32(0x8c0a5af4u, p - 0x29u);
            if (rd32(0x8c0a5aecu) == 0u) {
                wr32(0x8c0a5af8u, 3u);
            } else {
                wr32(0x8c0a5af8u, 2u);
            }
        }
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        k = rd32(0x8c0a5e5cu);
        if (rd32(0x8c0c9078u + 80u * k) != 0u) {
            wr32(0x8c0a5b00u, 1u);
        }
        return 0;

    case 48u:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 3u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        return 0;

    case 49u:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 2u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        return 0;

    case 50u:
    case 51u:
    case 52u:
    case 53u:
    case 54u:
    case 55u:
    case 56u:
        wr32(0x8c0a5af8u, 1u);
        wr32(0x8c0a5af4u, p - 0x32u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        k = rd32(0x8c0a5e5cu);
        if (rd32(0x8c0c9078u + 80u * k) != 0u) {
            wr32(0x8c0a5b00u, 1u);
        }
        return 0;

    case 57u:
    case 58u:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 1u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x08000000u);
        return 0;

    default:
        return (s32)call_r4(0x8c0248e0u, p);
    }
}
