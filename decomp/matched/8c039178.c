#include "tc_rt.h"

void fn_8c039178(u32 param_r4, u32 param_r5, s32 param_r6)
{
    /* Stack frame base (r15 after the prologue). The asm never gives r15 as an input,
     * so this is a fixed guest address in the RAM range. */
    u32 frame = 0x8cffdfb0u;
    u32 base = (u32)param_r6 + 4u;
    TcArgs args = {0};
    u32 i;
    u32 p;
    u32 q;
    u32 s;
    u32 p4;
    u32 t0;
    u32 t1;
    u32 t2;
    f32 b0;
    f32 x;
    f32 y;
    f32 z;
    f32 d0;
    f32 d1;
    f32 d2;

    /* mov.l r4,@r15 */
    wr32(frame, param_r4);

    /* jsr 0x8c063198: r4 = frame+0x28, r5 = param_r5, r6 = param_r6+4+0x10 */
    args.r[0] = frame + 0x28u;
    args.r[1] = param_r5;
    args.r[2] = base + 0x10u;
    args.r[3] = 0u;
    (void)tc_call(0x8c063198u, &args);

    for (i = 0u; i < 3u; i++) {
        p = frame + 4u + 12u * i;
        q = base + 0x40u + 4u * i;
        s = base + 0x1cu + 12u * i;

        /* jsr 0x8c062d38: r4 = p, r5 = param_r5, r6 = s */
        args.r[0] = p;
        args.r[1] = param_r5;
        args.r[2] = s;
        args.r[3] = 0u;
        (void)tc_call(0x8c062d38u, &args);

        b0 = rdf32(q);
        x = rdf32(p) * b0;
        y = rdf32(p + 4u) * b0;
        z = rdf32(p + 8u) * b0;
        wrf32(p + 8u, z);
        wrf32(p + 4u, y);
        wrf32(p, x);

        d0 = rdf32(frame + 0x28u);
        d0 = d0 - rdf32(p);
        d1 = rdf32(frame + 0x2cu);
        d1 = d1 - rdf32(p + 4u);
        d2 = rdf32(frame + 0x30u);
        d2 = d2 - rdf32(p + 8u);
        wrf32(frame + 0x30u, d2);
        wrf32(frame + 0x2cu, d1);
        wrf32(frame + 0x28u, d0);
    }

    /* jsr 0x8c06263a: r4 = r5 = frame+4, fr4 = 2.0 */
    args.r[0] = frame + 4u;
    args.r[1] = frame + 4u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 1.0f + 1.0f;
    (void)tc_callf(0x8c06263au, &args);

    t0 = rd32(frame + 0x28u);
    t1 = rd32(frame + 0x2cu);
    p4 = rd32(frame);
    wr32(p4, t0);
    wr32(p4 + 4u, t1);
    t2 = rd32(frame + 0x30u);
    wr32(p4 + 8u, t2);

    /* bsr 0x8c0390fc: r4 = p4, r5 = frame+4 */
    args.r[0] = p4;
    args.r[1] = frame + 4u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    (void)tc_call(0x8c0390fcu, &args);
}
