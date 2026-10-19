#include "tc_rt.h"

/* Argument block for a call that sets r4..r7 only (no float or stack arguments). */
static TcArgs int_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (k = 0u; k < 8u; k = k + 1u) {
        a.fr[k] = 0.0f;
        a.s[k] = 0u;
    }
    return a;
}

static u32 call_i(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = int_args(r4, r5, r6, r7);
    return tc_call(target, &a);
}

/* jsr 0x8c0482c0: r4 = *(0x8c0d35dc + 4 * idx), r5 given, fr4..fr8 given. */
static void call_482c0(u32 idx, u32 r5, f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs a = int_args(rd32(0x8c0d35dcu + 4u * idx), r5, 0u, 0u);

    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    (void)tc_call(0x8c0482c0u, &a);
}

/* Address of the 16-byte-by-5 table entry used by case 0x19. */
static u32 addr_19(void)
{
    return 0x8c0c9064u + 80u * rd32(0x8c0a5e5cu) + 4u * rd32(0x8c0a5af0u);
}

static void or_a6c(u32 bits)
{
    wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | bits);
}

/* Tail check shared by cases 0x29..0x2f and 0x32..0x38. */
static void flag_b00(void)
{
    if (rd32(0x8c0c9078u + 80u * rd32(0x8c0a5e5cu)) != 0u) {
        wr32(0x8c0a5b00u, 1u);
    }
}

s32 fn_8c0253f8(s32 param_2)
{
    u32 p = (u32)param_2;
    u32 i;
    u32 a0;
    u32 r4;
    s32 j;
    s32 t;
    f32 fr2;
    f32 fr3;

    switch (param_2) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
        if (rd32(0x8c0a6050u + 40u * p) == 3u) {
            if (rd32(0x8c0a605cu + 40u * p) == 0u) {
                return -1;
            }
            return (s32)(rd32(0x8c0a604cu + 40u * p) + 1u);
        }
        break;
    case 0x04:
        return (s32)rd32(0x8c0a5ac4u);
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
        return (s32)rd32(0x8c0a6048u + 40u * (p - 5u));
    case 0x09:
    case 0x0a:
    case 0x0b:
    case 0x0c:
        if (rd32(0x8c0a5ac4u) != 0u) {
            for (i = 0u; i < 4u; i = i + 1u) {
                if (rd32(0x8c0a6050u + 40u * i) == 3u && rd32(0x8c0a6048u + 40u * i) == p - 9u) {
                    return 1;
                }
            }
        }
        break;
    case 0x0d:
        wr32(0x8c0a5ac4u, 0u);
        for (i = 0u; i < 4u; i = i + 1u) {
            wr32(0x8c0a6050u + 40u * i, 0u);
            wr32(0x8c0a6048u + 40u * i, i);
            wr32(0x8c0a605cu + 40u * i, 1u);
            wr32(0x8c0a6064u + 40u * i, 0u);
            wr32(0x8c0a6068u + 40u * i, 1u);
            if (rd32(0x8c0a72d4u) != 0x8c0d5904u + 620u * i) {
                a0 = 0x8c0d5904u + 620u * i;
                wr32(a0, rd32(a0) & 0xfffffffeu);
            }
        }
        break;
    case 0x0e:
        return (s32)call_i(0x8c024744u, rd32(0x8c0a6020u), 0u, 0u, 0u);
    case 0x0f:
        if (rd32(0x8c0a5adcu) != 0u) {
            call_482c0(rd32(0x8c0a5adcu), 0u,
                       rdf32(0x8c0256a8u), rdf32(0x8c0256a4u), rdf32(0x8c0256a0u),
                       rdf32(0x8c02569cu), rdf32(0x8c025698u));
        }
        break;
    case 0x10:
        if (rd32(0x8c0a5adcu) != 0u) {
            wrf32(0x8c0a5b38u, 0.0f);
            if (rd32(0x8c0a5aecu) != 0u) {
                call_482c0(rd32(0x8c0a5adcu), 0u,
                           rdf32(0x8c025918u), rdf32(0x8c025914u), rdf32(0x8c025910u),
                           rdf32(0x8c02590cu), rdf32(0x8c025908u));
            } else {
                t = (s32)call_i(0x8c029f4eu, rd32(0x8c0a5e58u), rd32(0x8c0a5e54u), 0u, 0u);
                call_482c0(rd32(0x8c0a5adcu), (t > 2) ? 1u : 0u,
                           rdf32(0x8c025918u), rdf32(0x8c025914u), rdf32(0x8c025910u),
                           rdf32(0x8c02590cu), rdf32(0x8c025908u));
            }
        }
        break;
    case 0x11:
        return (s32)rd32(0x8c0a5ac8u);
    case 0x12:
        if (rd32(0x8c0a6010u) == 0u) {
            wr32(0x8c0a600cu, 0u);
            wr32(0x8c0a6008u, 0u);
            (void)call_i(0x8c022548u, 0u, 0u, 0u, 0u);
        }
        (void)call_i(0x8c0284b0u, 0u, 0u, 0u, 0u);
        wr32(0x8c0a6014u, 0u);
        wr32(0x8c0a6018u, 0u);
        (void)call_i(0x8c03d84cu, 0u, 0u, 0u, 0u);
        wr32(0x8c0a6000u, 0u);
        wr32(0x8c0a5ff8u, 0u);
        wr32(0x8c0a6004u, 1u);
        wr32(0x8c0a5ffcu, 1u);
        (void)call_i(0x8c03e478u, 0u, 0u, 0u, 0u);
        (void)call_i(0x8c018f42u, 0u, 0u, 0u, 0u);
        wr32(0x8c0a601cu, 0u);
        wr32(0x8c0a6020u, 0u);
        wr32(0x8c0a602cu, 0x69u);
        wr32(0x8c0a6030u, 0x69u);
        wr32(0x8c0a4140u, 0u);
        wr32(0x8c0a413cu, 0u);
        wr32(0x8c0a4138u, 0u);
        if (rd32(0x8c0a6028u) == 0u) {
            fr2 = 1.0f;
            fr3 = (f32)(s32)rd32(0x8c0a6030u);
            fr3 = fr3 * fr2;
            r4 = (u32)sh4_ftrc(fr3);
        } else {
            r4 = rd32(0x8c0a6030u);
        }
        (void)call_i(0x8c04a8b4u, r4, 0u, 0u, 0u);
        (void)call_i(0x8c04bfb2u, rd32(0x8c0a6038u), 0u, 0u, 0u);
        break;
    case 0x13:
        (void)call_i(0x8c04bfb2u, rd32(0x8c0a6038u), 0u, 0u, 0u);
        break;
    case 0x14:
        return (s32)call_i(0x8c02309au, rd32(0x8c0a5e58u), rd32(0x8c0a5e54u), 0u, 0u);
    case 0x15:
        return (s32)(rd32(0x8c0a5ad0u) + 1u);
    case 0x16:
        return (s32)rd32(0x8c0a5accu);
    case 0x17:
        return (s32)rd32(0x8c0a5aecu);
    case 0x18:
        return (s32)rd32(0x8c0a5af0u);
    case 0x19:
        /* Same address sequence as the original: entries 1 and 2 share a0, entries 3 and 4 re-read the indices. */
        a0 = addr_19();
        wr8(a0, rd8(0x8c0a61a8u));
        wr8(a0 + 1u, rd8(0x8c0a61a9u));
        a0 = addr_19();
        wr8(a0 + 2u, rd8(0x8c0a61aau));
        a0 = addr_19();
        wr8(a0 + 3u, (u8)0u);
        break;
    case 0x1a:
        if ((s32)rd32(0x8c0a7298u) >= 0 && (s32)rd32(0x8c0a729cu) >= 0) {
            r4 = rd32(0x8c0a7298u);
            t = (s32)call_i(0x8c022562u, r4, 0x8c0d3f60u + 16u * rd32(0x8c0a729cu), 0u, 0u);
            if (t != 0) {
                for (j = (s32)rd32(0x8c0a729cu); j < (s32)rd32(0x8c0a72a0u); j = j + 1) {
                    TcArgs s = int_args(r4, 0u, 0u, 0u);

                    s.rlo[0] = 0x8c0d3f60u + 16u * (u32)j; /* Shc_StrCpyUnaligned: r0 = dst, r1 = src */
                    s.rlo[1] = 0x8c0d3f60u + 16u * ((u32)j + 1u);
                    s.rlo[2] = 0u;
                    s.rlo[3] = 0u;
                    (void)tc_call(0x8c067e88u, &s);
                }
                wr32(0x8c0a72a0u, rd32(0x8c0a72a0u) - 1u);
            }
        }
        break;
    case 0x1b:
        {
            TcArgs s = int_args(p, 0u, 0u, 0u);

            s.rlo[0] = 0x8c0a72a4u; /* Shc_StrCpyUnaligned: r0 = dst, r1 = src */
            s.rlo[1] = 0x8c0a61a8u;
            s.rlo[2] = 0u;
            s.rlo[3] = 0u;
            (void)tc_call(0x8c067e88u, &s);
        }
        (void)call_i(0x8c03354cu, 0u, 0u, 0u, 0u);
        break;
    case 0x1c:
        if (call_i(0x8c032dd4u, 0u, 0u, 0u, 0u) != 0u) {
            return 1;
        }
        (void)call_i(0x8c033514u, 0u, 0u, 0u, 0u);
        break;
    case 0x1d:
        if (call_i(0x8c03280eu, 0u, 0u, 0u, 0u) != 0u) {
            return 1;
        }
        (void)call_i(0x8c033506u, 0u, 0u, 0u, 0u);
        break;
    case 0x1e:
        if (call_i(0x8c03280eu, 0u, 0u, 0u, 0u) != 0u &&
            call_i(0x8c032dd4u, 0u, 0u, 0u, 0u) != 0u) {
            return 1;
        }
        (void)call_i(0x8c0335f2u, 0u, 0u, 0u, 0u);
        break;
    case 0x1f:
        or_a6c(0x10000000u);
        break;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        wr32(0x8c0a5af4u, p - 0x20u);
        wr32(0x8c0a5af8u, 0u);
        or_a6c(0x08000000u);
        break;
    case 0x28:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 0u);
        or_a6c(0x08000000u);
        break;
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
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
        or_a6c(0x08000000u);
        flag_b00();
        break;
    case 0x30:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 3u);
        or_a6c(0x08000000u);
        break;
    case 0x31:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 2u);
        or_a6c(0x08000000u);
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
        wr32(0x8c0a5af8u, 1u);
        wr32(0x8c0a5af4u, p - 0x32u);
        or_a6c(0x08000000u);
        flag_b00();
        break;
    case 0x39:
    case 0x3a:
        wr32(0x8c0a5af4u, 7u);
        wr32(0x8c0a5af8u, 1u);
        or_a6c(0x08000000u);
        break;
    default:
        return (s32)call_i(0x8c0248e0u, p, 0u, 0u, 0u);
    }
    return 0;
}
