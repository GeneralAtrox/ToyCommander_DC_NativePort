#include "tc_rt.h"

static void set_stack_args(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c02d97c(void)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r15 = 0x8cffe000u;
    f32 fr3;
    u32 r6;
    u32 r7;

    r15 -= 4u;
    r15 -= 0x148u;
    if (rd32(0x8c0a5ae0u) != 0u) {
        set_stack_args(&a, r15);
        tc_call(0x8c0286e8u, &a);

        a.r[0] = r15 + 0x118u;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0u;
        set_stack_args(&a, r15);
        tc_call(0x8c0624b6u, &a);

        a.r[0] = r15 + 0x13cu;
        a.fr[0] = 0.0f;
        set_stack_args(&a, r15);
        tc_call(0x8c028528u, &a);

        fr3 = rdf32(0x8c02da50u);
        wrf32(r15 + 0x144u, fr3);

        a.r[0] = r15 + 0x10cu;
        a.fr[0] = 1.0f;
        set_stack_args(&a, r15);
        tc_call(0x8c028528u, &a);

        a.r[0] = r15 + 0x0cu;
        a.r[1] = r15 + 0x118u;
        a.r[2] = 0x80000004u;
        a.r[3] = r15 + 0x10cu;
        a.fr[0] = rdf32(0x8c02da58u);
        a.fr[1] = rdf32(0x8c02da54u);
        a.fr[2] = 1.0f;
        a.fr[3] = 1.0f;
        set_stack_args(&a, r15);
        tc_call(0x8c028660u, &a);

        a.r[0] = r15 + 0x0cu;
        set_stack_args(&a, r15);
        tc_call(0x8c053f18u, &a);

        wr32(r15 - 4u, 0xfa0u);
        fr3 = rdf32(0x8c0fc434u);
        r7 = (u32)sh4_ftrc(fr3);
        fr3 = rdf32(0x8c0fc430u);
        r6 = (u32)sh4_ftrc(fr3);
        a.r[0] = 0u;
        a.r[1] = 0u;
        a.r[2] = r6;
        a.r[3] = r7;
        set_stack_args(&a, r15 - 4u);
        tc_call(0x8c0299a4u, &a);

        a.r[0] = r15;
        a.fr[0] = 0.0f;
        set_stack_args(&a, r15);
        tc_call(0x8c028528u, &a);

        a.r[0] = r15;
        a.r[1] = 0u;
        a.r[2] = 0x7fffu;
        a.r[3] = 0u;
        a.fr[0] = rdf32(0x8c02da50u);
        set_stack_args(&a, r15);
        tc_call(0x8c061180u, &a);

        a.r[0] = rd32(0x8c0a5ae0u);
        a.r[1] = rd32(0x8c0cdd18u) + 8u;
        set_stack_args(&a, r15);
        tc_call(0x8c028f6au, &a);
    }
    r15 += 0x148u;
}
