#include "tc_rt.h"

static void call_85c(u32 r4, u32 r5, f32 fr4)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    tc_call(0x8c05a85cu, &args);
}

static void call_8ea(u32 r4, u32 r5)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    tc_call(0x8c05a8eau, &args);
}

static void call_894(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    tc_call(0x8c05a894u, &args);
}

static void call_af04(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5, u32 s0, u32 s1)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.s[0] = s0;
    args.s[1] = s1;
    tc_call(0x8c05af04u, &args);
}

void fn_8c05b2fc(s32 param_2, s32 param_3, s32 param_4)
{
    u32 a = (u32)param_2;   /* r11 */
    u32 b = (u32)param_3;   /* r13 */
    u32 c = (u32)param_4;   /* r12 */
    u32 f = 0x8cffdfb4u;    /* r15 after the prologue and frame allocation */
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    wr32(f + 0x0cu, b + 0x54u);
    fr4 = rdf32(0x8c05b3f8u);
    fr3 = rdf32(c + 0x4cu);
    fr2 = rdf32(b + 0x4cu);
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr4;
    wrf32(f + 0x08u, fr2);
    fr2 = rdf32(b + 0x50u);
    fr3 = rdf32(c + 0x50u);
    fr2 = fr2 + fr3;
    fr2 = fr2 * fr4;
    wrf32(f + 0x04u, fr2);
    fr4 = rdf32(a + 0x18u);
    call_85c(f + 0x2cu, a + 0x0cu, fr4);

    fr4 = 1.0f;
    fr3 = rdf32(f + 0x08u);
    if (fr3 > fr4) {
        wrf32(f + 0x08u, fr4);
    }
    fr3 = rdf32(f + 0x04u);
    if (fr3 > fr4) {
        wrf32(f + 0x04u, fr4);
    }

    fr3 = rdf32(c + 0x54u + 0x84u);
    wrf32(f + 0x10u, fr3);
    fr2 = rdf32(b + 0x54u + 0x84u);
    fr2 = fr2 + fr3;
    fr4 = fr4 / fr2;
    fr3 = fr4;
    wrf32(f, fr4);
    fr4 = rdf32(f + 0x10u);
    fr4 = fr4 * fr3;
    call_85c(f + 0x20u, f + 0x2cu, fr4);

    fr3 = rdf32(f);
    fr2 = rdf32(c + 0x54u + 0x84u);
    fr2 = fr2 * fr3;
    fr4 = fr2;
    fr4 = -fr4;
    call_85c(f + 0x14u, f + 0x2cu, fr4);

    call_8ea(b, f + 0x20u);
    call_8ea(c, f + 0x14u);
    call_894(f + 0x20u, a, b + 0x24u);
    call_894(f + 0x14u, a, c + 0x24u);

    wr32(f - 0x04u, a + 0x0cu);
    wr32(f - 0x08u, f + 0x14u);
    fr5 = rdf32(f + 0x04u);
    fr4 = rdf32(f + 0x08u);
    call_af04(a + 0x1cu, b, f + 0x20u, c, fr4, fr5, f + 0x14u, a + 0x0cu);
}
