#include "tc_rt.h"

/* fabs: clears the sign bit, like the SH-4 fabs instruction. */
static f32 fabs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* One table entry: the 16-bit result of 8c014aec is stored at
 * t0 + 0x18 + 24 * index + disp, then 8c014a74 is called for the same object. */
static void fill_entry(u32 t0, u32 index, u32 disp, u32 obj, u32 q)
{
    u32 addr = t0 + 0x18u + index * 0x18u + disp;
    u32 w;

    {
        TcArgs args = { { obj, 0u, 0u, 0u }, { 0.0f }, { addr } };
        w = tc_call(0x8c014aecu, &args);
    }

    wr16(addr, (u16)w);

    {
        TcArgs args = { { obj, q, rd32(obj + 0xcu) + 0x4000u, 0u }, { 0.0f }, { 0u } };
        (void)tc_call(0x8c014a74u, &args);
    }
}

void fn_8c039eb0(s32 param_3)
{
    u32 r4 = (u32)param_3;
    u32 base = rd32(r4 + 0x10cu);
    u32 tbl = rd32(base + 0x20cu);
    u32 a = rd32(base + 0x210u);
    u32 t0;
    u32 q;
    u32 n1;
    u32 n2;
    u32 n3;
    u32 counter;
    u32 p;
    u32 obj;
    u32 i;

    if (a == 0u) {
        return;
    }

    {
        TcArgs args = { { r4, 0u, 0u, 0u }, { 0.0f }, { 0u } };
        t0 = tc_call(0x8c0104feu, &args);
    }

    if ((s32)rd32(base + 0x144u) > 0) {
        u32 v = rd32(rd32(r4 + 0x100u));
        f32 fr4;
        f32 fr5;
        f32 fr6;
        f32 fr7;
        f32 fret;

        fr6 = 1.0f;
        fr7 = fabs_f32(rdf32(base + 0x17cu));
        fr5 = rdf32(0x8c039f30u);
        if (v == 11u) {
            fr4 = rdf32(0x8c039f34u);
        } else {
            fr4 = rdf32(0x8c039f38u);
        }

        {
            TcArgs fargs = { { 0u, 0u, 0u, 0u }, { fr4, fr5, fr6, fr7 }, { 0u } };
            fret = tc_callf(0x8c04f16cu, &fargs);
        }
        q = (u32)sh4_ftrc(fret);
    } else {
        q = 200000u;
    }

    n1 = rd32(tbl + 0x10u);
    if ((s32)n1 > 0) {
        p = rd32(tbl + 0x14u);
        obj = rd32(a + 0x8u);
        counter = n1;
        do {
            i = rd32(p);
            fill_entry(t0, i, 0x0cu, obj, q);
            obj += 0x14u;
            p += 4u;
            counter -= 1u;
        } while ((s32)counter > 0);
    }

    n2 = rd32(tbl + 0x18u);
    if ((s32)n2 > 0) {
        p = rd32(tbl + 0x1cu);
        obj = rd32(a + 0xcu);
        counter = n2;
        do {
            i = rd32(p);
            fill_entry(t0, i, 0x0eu, obj, q);
            obj += 0x14u;
            p += 4u;
            counter -= 1u;
        } while ((s32)counter > 0);
    }

    n3 = rd32(tbl + 0x20u);
    if ((s32)n3 > 0) {
        p = rd32(tbl + 0x24u);
        obj = rd32(a + 0x10u);
        counter = n3;
        do {
            i = rd32(p);
            fill_entry(t0, i, 0x10u, obj, q);
            obj += 0x14u;
            p += 4u;
            counter -= 1u;
        } while ((s32)counter > 0);
    }
}
