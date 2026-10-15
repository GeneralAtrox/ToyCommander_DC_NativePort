#include "tc_rt.h"

static f32 fabs_f32(f32 x)
{
    return x < 0.0f ? -x : x;
}

static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    return tc_call(target, &a);
}

static void call_fr(u32 target, u32 r4, u32 r5, f32 fr4)
{
    TcArgs a = { { r4, r5, 0, 0 }, { fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    (void)tc_callf(target, &a);
}

/* mov.l r2,@(r0,r12) with bit 17 cleared, then jsr 0x8c03d09e (r4 = arg) */
static void clear_flag_and_call(u32 base, u32 arg)
{
    wr32(base + 100u, rd32(base + 100u) & 0xfffdffffu);
    call_r(0x8c03d09eu, arg, 0u, 0u);
}

void fn_8c01b460(s32 param_2, s32 param_3)
{
    u32 r12 = (u32)param_3;
    u32 sp = 0x8cffdfdcu;   /* r15 at entry (0x8cffe000) minus the 36-byte frame */
    u32 r4 = 0x8c0d5904u + 620u * (u32)param_2;
    u32 r11 = rd32(r12 + 264u);
    u32 r13 = rd32(r12 + 268u);
    u32 r8 = rd32(r4 + 528u);
    u32 r10 = 372u + r13;
    u32 r5 = 0;
    s32 t = 0;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;

    call_r(0x8c01b1b6u, r4, sp, sp + 4u);

    if ((rd32(r12 + 100u) & 0x20000u) == 0u) {
        goto lab_8c01b560;
    }

    wrf32(r13 + 352u, 0.0f);
    if (call_r(0x8c03b3fcu, r12, 0u, 0u) != 0u) {
        goto lab_8c01b4cc;
    }
    r5 = rd32(r13 + 364u) << 1;
    call_fr(0x8c0147acu, r10, r5, 1.0f);
    clear_flag_and_call(r12, r11);

lab_8c01b4cc:
    fr3 = 0.0f;
    fr2 = rdf32(r11 + 320u);
    if (!(fr2 > fr3)) {
        goto lab_8c01b51c;
    }
    fr2 = rdf32(sp);
    if (!(fr2 > fr3)) {
        goto lab_8c01b4ec;
    }
    r5 = rd32(r13 + 368u) << 1;
    call_fr(0x8c0147acu, r10, r5, 0.0f);
    goto lab_8c01b6a8;

lab_8c01b4ec:
    r5 = rd32(r13 + 364u);
    call_fr(0x8c0147acu, r10, r5, rdf32(sp + 4u));
    fr3 = rdf32(r11 + 304u);
    fr2 = rdf32(r11 + 320u);
    if (!(fr3 > fr2)) {
        clear_flag_and_call(r12, r11);
    }
    goto lab_8c01b6a8;

lab_8c01b51c:
    fr2 = rdf32(sp + 4u);
    if (fr2 > fr3) {
        r5 = rd32(r13 + 364u);
        call_fr(0x8c0147acu, r10, r5, 1.0f);
    }
    goto lab_8c01b6a8;

lab_8c01b560:
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (!(fr2 > fr3)) {
        goto lab_8c01b5cc;
    }
    fr2 = rdf32(r11 + 304u);
    fr1 = rdf32(r11 + 320u);
    if (fr1 > fr2) {
        goto lab_8c01b5cc;
    }
    if (call_r(0x8c03b3fcu, r12, 0u, 0u) == 0u) {
        goto lab_8c01b5cc;
    }
    if (call_r(0x8c034978u, r13 + 216u, r11, 5000u) == 0u) {
        goto lab_8c01b5cc;
    }
    wr32(r12 + 100u, rd32(r12 + 100u) | 0x20000u);
    call_r(0x8c014a74u, r13 + 704u, 0x8000u, 0u);
    wrf32(r13 + 352u, 0.0f);
    r5 = rd32(r13 + 364u) << 2;
    call_fr(0x8c0147acu, r10, r5, 0.0f);
    call_r(0x8c03c854u, r11, 0u, 0u);
    call_r(0x8c039c7au, r12, 0u, 0u);
    call_r(0x8c0497d4u, r12, 0u, 0u);
    goto lab_8c01b6a8;

lab_8c01b5cc:
    if ((rd32(r12 + 100u) & 0x8000u) == 0u) {
        goto lab_8c01b5e8;
    }
    t = (s32)rd32(r13 + 364u);
    if (t < 0) {
        t += 3;
    }
    t = t >> 2;
    call_fr(0x8c0147acu, r10, (u32)t, 1.0f);
    goto lab_8c01b636;

lab_8c01b5e8:
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (!(fr2 == fr3)) {
        goto lab_8c01b604;
    }
    fr1 = rdf32(sp + 4u);
    if (!(fr1 == fr3)) {
        goto lab_8c01b604;
    }
    r5 = rd32(r13 + 368u);
    call_fr(0x8c0147acu, r10, r5, rdf32(0x8c01b67cu));
    goto lab_8c01b636;

lab_8c01b604:
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (!(fr2 > fr3)) {
        goto lab_8c01b624;
    }
    t = (s32)rd32(r13 + 364u);
    t = (t + (t < 0 ? 1 : 0)) >> 1;
    call_fr(0x8c0147acu, r10, (u32)t, rdf32(0x8c01b680u));
    goto lab_8c01b636;

lab_8c01b624:
    fr1 = rdf32(sp + 4u);
    if (!(fr1 > fr3)) {
        goto lab_8c01b636;
    }
    r5 = rd32(r13 + 364u);
    call_fr(0x8c0147acu, r10, r5, 1.0f);

lab_8c01b636:
    fr3 = rdf32(r8 + 16u);
    fr2 = rdf32(0x8c01b684u);
    fr3 = fabs_f32(fr3);
    if (!(fr2 > fr3)) {
        goto lab_8c01b688;
    }
    wrf32(r13 + 352u, 0.0f);
    goto lab_8c01b6a8;

lab_8c01b688:
    if (rd32(0x8c0a4138u) == 0u) {
        goto lab_8c01b69e;
    }
    if (rd32(0x8c0a72fcu) != 0u) {
        goto lab_8c01b69e;
    }
    fr3 = rdf32(r8 + 16u);
    goto lab_8c01b6a4;

lab_8c01b69e:
    fr3 = -rdf32(r8 + 16u);

lab_8c01b6a4:
    wrf32(r13 + 352u, fr3);

lab_8c01b6a8:
    fr3 = rdf32(r8 + 12u);
    fr2 = rdf32(0x8c01b794u);
    fr3 = fabs_f32(fr3);
    if (!(fr2 > fr3)) {
        goto lab_8c01b6ba;
    }
    fr3 = 0.0f;
    goto lab_8c01b6be;

lab_8c01b6ba:
    fr3 = rdf32(r8 + 12u);

lab_8c01b6be:
    wrf32(r13 + 348u, fr3);
}
