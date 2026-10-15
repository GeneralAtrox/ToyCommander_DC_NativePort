#include "tc_rt.h"

void fn_8c02f48c(s32 param_2)
{
    u32 p = (u32)param_2;
    u32 base = 0x8c0d5904u + 620u * p;
    u32 t = 0u;
    u32 u = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 v = 0u;
    u32 q = 0u;
    u32 pp = 0u;
    u32 vv = 0u;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 f0 = 0.0f;
    f32 f4 = 0.0f;
    f32 f8 = 0.0f;
    f32 fc = 0.0f;
    f32 f10 = 0.0f;
    f32 f14 = 0.0f;
    f32 f18 = 0.0f;
    f32 f1c = 0.0f;
    f32 f20 = 0.0f;
    f32 f24 = 0.0f;

    if (base == 0u) {
        return;
    }

    fr3 = (f32)(s32)rd32(base + 0x64u);
    f4 = fr3;
    fr3 = (f32)(s32)rd32(base + 0x68u);
    f0 = fr3;
    fr3 = (f32)(s32)rd32(base + 0x6cu);
    f8 = f4 + fr3;
    fr3 = (f32)(s32)rd32(base + 0x70u);
    fc = f0 + fr3;

    t = 0x8c0a6048u + 40u * p;
    if (rd32(t + 0x24u) != 0u) {
        r8 = 0xff04192eu;
        r10 = 0xff1031c9u;
        r9 = 0xffb9bcdcu;
    } else {
        r8 = 0xff2e1904u;
        r10 = 0xff961404u;
        r9 = 0xffff1414u;
    }

    fr8 = rdf32(0x8c02f690u);
    fr3 = rdf32(0x8c02f694u);
    f14 = f0 + fr3;
    {
        TcArgs a = {0};
        a.r[0] = r9;
        a.r[1] = r9;
        a.r[2] = r10;
        a.r[3] = r10;
        a.fr[0] = f4;
        a.fr[1] = f0;
        a.fr[2] = f8;
        a.fr[3] = f14;
        a.fr[4] = fr8;
        (void)tc_call(0x8c051410u, &a);
    }

    fr8 = rdf32(0x8c02f690u);
    {
        TcArgs a = {0};
        a.r[0] = r10;
        a.r[1] = r10;
        a.r[2] = r8;
        a.r[3] = r8;
        a.fr[0] = f4;
        a.fr[1] = f14;
        a.fr[2] = f8;
        a.fr[3] = fc;
        a.fr[4] = fr8;
        (void)tc_call(0x8c051410u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = 0x2aaau;
        (void)tc_call(0x8c028e94u, &a);
    }

    r9 = 4000u;
    v = rd32(t + 4u);
    u = 76u * v + 0x8c0cd418u;

    fr3 = f0;
    fr2 = fc - fr3;
    fr1 = f8 - f4;
    {
        TcArgs a = {0};
        a.r[0] = (u32)sh4_ftrc(f4);
        a.r[1] = (u32)sh4_ftrc(f0);
        a.r[2] = (u32)sh4_ftrc(fr1);
        a.r[3] = (u32)sh4_ftrc(fr2);
        a.s[0] = r9;
        (void)tc_call(0x8c0299a4u, &a);
    }

    v = rd32(0x8c0a76c4u);
    {
        TcArgs a = {0};
        a.r[0] = u;
        a.r[1] = 50u * v;
        (void)tc_call(0x8c062ca0u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = u + 0x24u;
        a.fr[0] = 0.0f;
        (void)tc_call(0x8c028528u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = u + 0x24u;
        a.r[1] = r9;
        a.r[2] = 0u;
        a.r[3] = 0u;
        a.fr[0] = rdf32(0x8c02f6b4u);
        (void)tc_call(0x8c061180u, &a);
    }

    wrf32(u + 0x28u, rdf32(0x8c02f6bcu));
    {
        TcArgs a = {0};
        a.r[0] = u;
        a.r[1] = 0u;
        (void)tc_call(0x8c028f6au, &a);
    }

    f10 = 0.0f;
    if ((s32)rd32(0x8c0a72f4u) < 3) {
        f10 = rdf32(0x8c02f694u);
    }

    fr8 = rdf32(0x8c02f6ccu);
    fr2 = f0;
    fr3 = rdf32(0x8c02f6d0u);
    fr2 = fr2 + fr3;
    f1c = fr2;
    fr1 = f10;
    fr0 = f4;
    fr0 = fr0 + fr1;
    f18 = fr0;
    fr3 = rdf32(0x8c02f6d4u);
    fr6 = f18 + fr3;
    fr3 = f0;
    fr1 = rdf32(0x8c02f6d8u);
    fr3 = fr3 + fr1;
    f20 = fr3;
    fr1 = rdf32(0x8c02f6dcu);
    fr5 = f20;
    fr4 = f18 + fr1;
    fr7 = f1c;
    {
        TcArgs a = {0};
        a.r[0] = 0x8c0cd33cu;
        a.r[1] = rd32(0x8c0cd33cu + 0x10u);
        a.r[2] = 0xffffffffu;
        a.r[3] = 0u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        (void)tc_call(0x8c029308u, &a);
    }

    fr8 = rdf32(0x8c02f6ccu);
    fr7 = f1c;
    fr3 = f10;
    fr2 = f8;
    fr2 = fr2 - fr3;
    f24 = fr2;
    fr1 = rdf32(0x8c02f6e4u);
    fr6 = fr2 + fr1;
    fr5 = f20;
    fr4 = fr2;
    fr3 = rdf32(0x8c02f810u);
    fr4 = fr4 + fr3;
    {
        TcArgs a = {0};
        a.r[0] = 0x8c0cd33cu;
        a.r[1] = rd32(0x8c0cd33cu + 0x10u);
        a.r[2] = 0xffffffffu;
        a.r[3] = 0u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        (void)tc_call(0x8c029308u, &a);
    }

    fr3 = fc;
    fr2 = f8;
    {
        TcArgs a = {0};
        a.r[0] = (u32)sh4_ftrc(fr2) + 0xffffff6fu;
        a.r[1] = (u32)sh4_ftrc(fr3) - 100u;
        a.r[2] = 90u;
        a.r[3] = 90u;
        a.s[0] = r9;
        (void)tc_call(0x8c0299a4u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = 0x5555u;
        (void)tc_call(0x8c028e94u, &a);
    }

    vv = rd32(0x8c0cabc8u);
    if (vv == 0u) {
        return;
    }

    {
        TcArgs a = {0};
        a.r[0] = vv + 0x24u;
        a.fr[0] = 0.0f;
        (void)tc_call(0x8c028528u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = vv + 0x24u;
        a.r[1] = 10000u;
        a.r[2] = 32767u;
        a.r[3] = 0u;
        a.fr[0] = rdf32(0x8c02f828u);
        (void)tc_call(0x8c061180u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = vv;
        a.r[1] = rd32(0x8c0a76c4u);
        (void)tc_call(0x8c05078cu, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = vv;
        a.r[1] = rd32(0x8c0cac1cu) + 8u;
        (void)tc_call(0x8c028f6au, &a);
    }

    fr7 = rdf32(0x8c02f844u);
    fr3 = rdf32(0x8c02f810u);
    fr6 = fc + fr3;
    fr3 = rdf32(0x8c02f848u);
    fr5 = f8 + fr3;
    fr4 = rdf32(0x8c02f850u);
    {
        TcArgs a = {0};
        a.r[0] = rd32(0x8c0d3c40u);
        a.r[1] = 0u;
        a.r[2] = 1u;
        a.r[3] = 0xffffe700u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.s[0] = 0xff11429eu;
        a.s[1] = 1u;
        (void)tc_call(0x8c02872cu, &a);
    }

    pp = rd32(base + 0x220u);
    q = rd32(pp + 0x0cu);
    if ((q & 0x10u) != 0u) {
        {
            TcArgs a = {0};
            a.r[0] = 1u;
            (void)tc_call(0x8c03119eu, &a);
        }
        wr32(t + 0x14u, 1u);
        wr32(t + 0x24u, 0u);
        return;
    }

    pp = rd32(base + 0x220u);
    q = rd32(pp + 0x0cu);
    if ((q & 0x1100u) != 0u) {
        {
            TcArgs a = {0};
            a.r[0] = 0u;
            (void)tc_call(0x8c03119eu, &a);
        }
        v = rd32(t + 4u);
        if ((s32)v > 0) {
            wr32(t + 4u, rd32(t + 4u) - 1u);
        } else {
            wr32(t + 4u, 26u);
        }
        return;
    }

    pp = rd32(base + 0x220u);
    q = rd32(pp + 0x0cu);
    if ((q & 0x2200u) == 0u) {
        return;
    }
    {
        TcArgs a = {0};
        a.r[0] = 0u;
        (void)tc_call(0x8c03119eu, &a);
    }
    v = rd32(t + 4u);
    if ((s32)v >= 26) {
        wr32(t + 4u, 0u);
    } else {
        wr32(t + 4u, v + 1u);
    }
}
