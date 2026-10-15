#include "tc_rt.h"

static u32 call_u(u32 target, u32 r4)
{
    TcArgs args = {{r4, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    return tc_call(target, &args);
}

static f32 call_f(u32 target, u32 r4)
{
    TcArgs args = {{r4, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    return tc_callf(target, &args);
}

u32 fn_8c060578(s32 param_r4)
{
    /* sp: guest address of the stack frame (r15). */
    const u32 sp = 0x8cffdfc0u;
    const u32 p = (u32)param_r4;
    u32 r13 = 0u;
    u32 r12 = 0x8c0fd65cu;
    u32 q;
    u32 r9;
    u32 cnt;
    u32 ptr;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    wr32(sp, rd32(p + 0x3cu));
    if ((rd8(p + 0x30u) & 0x2u) == 0u)
    {
        goto end;
    }
    if (rd32(sp) == 0u)
    {
        r13 = 4u;
        goto end;
    }
    call_u(0x8c063588u, p + 0x24u);
    q = rd32(sp);
    if (rd8(q) != 0u)
    {
        goto path_b;
    }

    q = rd32(sp) + 4u;
    wr32(sp, q);
    call_u(0x8c0635e8u, q + 0x10u);
    call_u(0x8c0635b8u, sp + 0x18u);
    call_u(0x8c0613ccu, rd32(sp) + 0x1cu);
    call_u(0x8c061b50u, rd32(sp) + 0x40u);
    fr0 = call_f(0x8c061270u, 0x8c0fd5a4u);
    fr3 = rdf32(r12);
    r12 += 4u;
    fr0 = fr0 - fr3;
    wrf32(sp + 8u, fr0);
    call_u(0x8c063588u, 0x8c0fd5a4u);
    call_u(0x8c061bc0u, 0u);
    fr0 = call_f(0x8c0636b0u, 0u);
    fr5 = fr0;
    fr4 = rdf32(sp + 8u);
    fr3 = rdf32(sp + 8u);
    fr3 = fr3 - fr5;
    wrf32(sp + 8u, fr3);
    fr2 = rdf32(0x8c0fd5f8u);
    fr4 = fr4 + fr5;
    if (fr3 > fr2)
    {
        goto end;
    }

    fr3 = rdf32(0x8c0fd5fcu);
    if (fr3 > fr4)
    {
        goto end;
    }

    fr2 = rdf32(sp + 8u);
    fr3 = rdf32(0x8c0fd5fcu);
    if (fr3 > fr2)
    {
        r13 = 4u;
    }
    else
    {
        fr1 = rdf32(0x8c0fd5f8u);
        if (fr4 > fr1)
        {
            r13 = 4u;
        }
        else
        {
            r13 = 0xcu;
        }
    }

    wr32(sp, 4u);
    wr32(sp + 4u, 0x8c0fd62cu);
loop1:
    call_u(0x8c063588u, rd32(sp + 4u));
    fr0 = call_f(0x8c061270u, sp + 0x18u);
    wrf32(sp + 0x10u, fr0);
    call_u(0x8c061bc0u, 0u);
    fr0 = call_f(0x8c0636b0u, 0u);
    fr3 = rdf32(sp + 0x10u);
    fr3 = fr3 - fr0;
    wrf32(sp + 0x10u, fr3);
    fr2 = rdf32(r12);
    if (fr3 > fr2)
    {
        r13 = 0u;
        goto after_loop1;
    }
    r12 += 4u;
    cnt = rd32(sp) - 1u;
    wr32(sp, cnt);
    ptr = rd32(sp + 4u) + 0xcu;
    wr32(sp + 4u, ptr);
    if ((s32)cnt > 0)
    {
        goto loop1;
    }
after_loop1:
    if (r13 != 0xcu)
    {
        goto end;
    }

    call_u(0x8c063588u, 0x8c0fd58cu);
    call_u(0x8c061bc0u, 0u);
    fr0 = call_f(0x8c0636b0u, 0u);
    wrf32(sp + 0x14u, fr0);
    call_u(0x8c063588u, 0x8c0fd598u);
    call_u(0x8c061bc0u, 0u);
    fr0 = call_f(0x8c0636b0u, 0u);
    fr2 = rdf32(0x8c0fd604u);
    fr3 = rdf32(0x8c0fd608u);
    fr1 = rdf32(sp + 0x14u);
    fr4 = fr0;
    fr2 = fr2 * fr3;
    fr0 = rdf32(sp + 8u);
    fr3 = fr0;
    fr3 = fr3 * fr0;
    fr2 = fr2 * fr1;
    fr1 = rdf32(0x8c060804u);
    fr3 = fr3 * fr1;
    fr2 = fr2 * fr4;
    if (fr3 > fr2)
    {
        r13 = 0u;
    }
    goto end;

path_b:
    q = rd32(sp);
    r9 = q + 4u;
    call_u(0x8c0635e8u, r9);
    fr0 = call_f(0x8c061270u, 0x8c0fd5a4u);
    fr3 = rdf32(r12);
    r12 += 4u;
    fr0 = fr0 - fr3;
    wrf32(sp + 0xcu, fr0);
    fr5 = rdf32(r9 + 0xcu);
    fr3 = fr0;
    fr3 = fr3 - fr5;
    fr4 = fr0;
    wrf32(sp + 0xcu, fr3);
    fr2 = rdf32(0x8c0fd5f8u);
    fr4 = fr4 + fr5;
    if (fr3 > fr2)
    {
        goto end;
    }

    fr3 = rdf32(0x8c0fd5fcu);
    if (fr3 > fr4)
    {
        goto end;
    }

    fr2 = rdf32(sp + 0xcu);
    fr3 = rdf32(0x8c0fd5fcu);
    if (fr3 > fr2)
    {
        r13 = 4u;
    }
    else
    {
        fr1 = rdf32(0x8c0fd5f8u);
        if (fr4 > fr1)
        {
            r13 = 4u;
        }
        else
        {
            r13 = 0xcu;
        }
    }

    wr32(sp + 4u, 4u);
    wr32(sp, 0x8c0fd62cu);
loop2:
    fr0 = call_f(0x8c061270u, rd32(sp));
    fr3 = rdf32(r9 + 0xcu);
    fr0 = fr0 - fr3;
    fr3 = rdf32(r12);
    if (fr0 > fr3)
    {
        r13 = 0u;
        goto after_loop2;
    }
    cnt = rd32(sp + 4u) - 1u;
    r12 += 4u;
    wr32(sp + 4u, cnt);
    ptr = rd32(sp) + 0xcu;
    wr32(sp, ptr);
    if ((s32)cnt > 0)
    {
        goto loop2;
    }
after_loop2:
    if (r13 != 0xcu)
    {
        goto end;
    }

    fr4 = rdf32(r9 + 0xcu);
    fr2 = rdf32(0x8c0fd604u);
    fr3 = fr4;
    fr3 = fr3 * fr4;
    fr0 = rdf32(sp + 0xcu);
    fr3 = fr3 * fr2;
    fr2 = fr0;
    fr1 = rdf32(0x8c0fd608u);
    fr2 = fr2 * fr0;
    fr3 = fr3 * fr1;
    fr1 = rdf32(0x8c060804u);
    fr2 = fr2 * fr1;
    if (fr2 > fr3)
    {
        r13 = 0u;
    }

end:
    wr32(p + 0x30u, (rd32(p + 0x30u) & 0xfffffff3u) | r13);
    return r13;
}
