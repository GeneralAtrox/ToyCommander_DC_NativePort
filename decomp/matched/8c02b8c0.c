#include "tc_rt.h"

/* Loads the callee's stack words s[0..7] from the guest frame at `frame` (r15 at the call). */
static void fill_stack_args(TcArgs *args, u32 frame)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(frame + 4 * i);
    }
}

/* Calls a callee that takes integer arguments in r4..r7. */
static u32 call_int(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, u32 frame)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    fill_stack_args(&args, frame);
    return tc_call(target, &args);
}

u32 fn_8c02b8c0(s32 param_r4, f32 param_r5, u32 param_r6, s32 param_r7)
{
    union {
        f32 f;
        u32 u;
    } r5_in;
    TcArgs fargs = {0};
    u32 sp = 0x8cffe000u - 0x44u; /* r15 after the prologue */
    u32 r4 = (u32)param_r4;
    u32 r5;
    u32 r6 = param_r6;
    u32 d = (u32)param_r7;
    u32 d4 = d << 2;
    u32 g1d = 0x8c0d3f40u + d4;
    u32 r9 = 0;
    u32 ri;
    u32 x;
    u32 y;
    u32 z;
    u32 w;
    u32 ret;
    u32 r5n;
    f32 fx;
    f32 fy;
    f32 k0;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 m1;
    f32 m2;
    f32 m3;
    f32 m4;
    f32 m5;

    r5_in.f = param_r5;
    r5 = r5_in.u;

    wr32(sp + 0x10u, r4);
    wr32(sp + 0x0cu, r5);
    wr32(sp + 0x14u, r6);

    ri = call_int(0x8c067a00u, d, 0u, 0u, 0u, sp);
    wr32(g1d, 0u);
    if ((rd32(ri + 4u) & 4u) == 0u) {
        return 0u;
    }

    x = call_int(0x8c0286feu, d, 0x8c09f9a8u, 0u, 0u, sp);
    if (x != 0u) {
        y = call_int(0x8c02870au, d, sp + 0x18u, 0u, 0u, sp);
        wr32(sp, g1d);
        if (y == 0u) {
            for (;;) {
                z = call_int(0x8c04f804u, sp + 0x18u, 0x8c09f9b8u, 8u, 0u, sp);
                if (z == 0u) {
                    wr32(rd32(sp), 1u);
                    r9 = 1u;
                    break;
                }
                w = call_int(0x8c028718u, d, sp + 0x18u, 0u, 0u, sp);
                if (w != 0u) {
                    break;
                }
            }
        }
        if (rd32(g1d) == 0u) {
            ret = call_int(0x8c028704u, d, 0u, 0u, 0u, sp);
            if (ret >= 1024u) {
                wr32(g1d, 1u);
                r9 = 1u;
            }
        }
    } else {
        ret = call_int(0x8c028704u, d, 0u, 0u, 0u, sp);
        if (ret >= 4096u) {
            y = call_int(0x8c02870au, d, sp + 0x18u, 0u, 0u, sp);
            wr32(sp, g1d);
            if (y == 0u) {
                for (;;) {
                    z = call_int(0x8c04f804u, sp + 0x18u, 0x8c09f9b8u, 8u, 0u, sp);
                    if (z == 0u) {
                        wr32(rd32(sp), 1u);
                        r9 = 1u;
                        break;
                    }
                    w = call_int(0x8c028718u, d, sp + 0x18u, 0u, 0u, sp);
                    if (w != 0u) {
                        break;
                    }
                }
            }
        }
    }

    if (rd32(g1d) == 0u) {
        ret = call_int(0x8c028704u, d, 0u, 0u, 0u, sp);
        if (ret >= 5120u) {
            wr32(g1d, 1u);
        }
    }

    if ((s32)rd32(0x8c0a7298u) < 0 ||
        rd32(0x8c0d3f40u + (rd32(0x8c0a7298u) << 2)) == 0u) {
        if (rd32(g1d) != 0u) {
            wr32(0x8c0a7298u, d);
        }
    }

    wr32(sp - 4u, 4000u);
    call_int(0x8c0299a4u, r4, r5, 100u, 100u, sp - 4u);

    k0 = rdf32(0x8c02bb30u);
    fargs.r[0] = 0x8c0cf948u;
    fargs.r[1] = 14383u;
    fargs.r[2] = r6;
    fargs.r[3] = 0u;
    fargs.fr[0] = k0;
    fill_stack_args(&fargs, sp);
    tc_call(0x8c061180u, &fargs);

    if (rd32(0x8c0a7298u) == d) {
        call_int(0x8c05078cu, 0x8c0cf924u, rd32(0x8c0a76c4u), 0u, 0u, sp);
        r5n = rd32(0x8c0cf9b8u) + 8u;
    } else {
        r5n = 0u;
    }
    call_int(0x8c028f6au, 0x8c0cf924u, r5n, 0u, 0u, sp);

    fx = (f32)(s32)r5;
    wrf32(sp + 4u, fx);
    fy = (f32)param_r4;
    wrf32(sp + 8u, fy);

    if (rd32(g1d) == 0u) {
        k1 = rdf32(0x8c02bb50u);
        k2 = rdf32(0x8c02bb54u);
        k3 = rdf32(0x8c02bb58u);
        fargs.r[0] = 0x8c0d02acu;
        fargs.r[1] = rd32(0x8c0d02bcu);
        fargs.r[2] = 0xffffffffu;
        fargs.r[3] = 0u;
        fargs.fr[0] = fy + k3;
        fargs.fr[1] = fx + k3;
        fargs.fr[2] = fy + k2;
        fargs.fr[3] = fx + k2;
        fargs.fr[4] = k1;
        fill_stack_args(&fargs, sp);
        tc_call(0x8c029308u, &fargs);
        return 0u;
    }

    if (r9 == 0u) {
        return 1u;
    }

    m1 = rdf32(0x8c02bc34u);
    m2 = rdf32(0x8c02bc38u);
    m3 = rdf32(0x8c02bc3cu);
    m4 = rdf32(0x8c02bc40u);
    m5 = rdf32(0x8c02bc44u);
    wr32(sp, 0x8c0cd3a0u);
    fargs.r[0] = 0x8c0cd3a0u;
    fargs.r[1] = rd32(0x8c0cd3a0u + 0x10u);
    fargs.r[2] = 0xffffffffu;
    fargs.r[3] = 0u;
    fargs.fr[0] = fy + m5;
    fargs.fr[1] = fx + m4;
    fargs.fr[2] = fy + m3;
    fargs.fr[3] = fx + m2;
    fargs.fr[4] = m1;
    fill_stack_args(&fargs, sp);
    tc_call(0x8c029308u, &fargs);
    return 1u;
}
