#include "tc_rt.h"

/* jsr @r11 to 0x8c068220. No argument registers are compared for this callee,
 * so r5-r7 and fr4-fr11 are passed as zero. The stack words are read from the
 * frame at sp, the same words the original has at @(0..28,r15) at the call. */
static u32 call_8c068220(u32 sp, u32 r4)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(0x8c068220, &args);
}

void fn_8c05438a(s32 param_r4)
{
    u32 r12 = (u32)param_r4;
    u32 r4 = (u32)param_r4;
    /* r15 after the prologue: entry 0x8cffe000, four pushes, then add #-0x14 */
    u32 sp = 0x8cffdfdc;
    u32 ret;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    if (rd32(r12 + 0x78) == 0) {
        return;
    }

    /* 8c0543a2: copy [0xf4..0xfc] to [0x88..0x90] */
    wr32(r12 + 0x88, rd32(r12 + 0xf4));
    wr32(r12 + 0x8c, rd32(r12 + 0xf8));
    wr32(r12 + 0x90, rd32(r12 + 0xfc));

    fr3 = rdf32(r12 + 0x94);
    if (fr3 == 0.0f) {
        /* 8c05443c: copy [0x7c..0x84] to [0xf4..0xfc] */
        wr32(r12 + 0xf4, rd32(r12 + 0x7c));
        wr32(r12 + 0xf8, rd32(r12 + 0x80));
        wr32(r12 + 0xfc, rd32(r12 + 0x84));
    } else {
        /* 8c0543c2 */
        wrf32(sp + 0xc, fr3);
        wr32(sp + 8, r12 + 0x7c);
        ret = call_8c068220(sp, r4);
        fr2 = rdf32(sp + 0xc);
        fr3 = (f32)(s32)ret;
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054434);
        fr1 = rdf32(0x8c054438);
        fr0 = rdf32(sp + 0xc);
        fr2 = fr2 * fr3;
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr2;
        wrf32(sp, fr2);
        r4 = rd32(sp + 8);
        fr6 = rdf32(r4);
        r4 += 4;
        fr5 = rdf32(r4);
        r4 += 4;
        fr6 = fr6 * fr3;
        fr4 = rdf32(r4);
        fr5 = fr5 * fr3;
        fr4 = fr4 * fr3;
        wrf32(r12 + 0xfc, fr4);
        wrf32(r12 + 0xf8, fr5);
        wrf32(r12 + 0xf4, fr6);
    }

    /* 8c054450 */
    fr3 = rdf32(r12 + 0xb0);
    if (fr3 == 0.0f) {
        /* 8c0544ac: copy [0x98..0xa0] to [0xa4..0xac] */
        wr32(r12 + 0xa4, rd32(r12 + 0x98));
        wr32(r12 + 0xa8, rd32(r12 + 0x9c));
        wr32(r12 + 0xac, rd32(r12 + 0xa0));
    } else {
        /* 8c05445a */
        wrf32(sp + 0x10, fr3);
        wr32(sp + 8, r12 + 0x98);
        ret = call_8c068220(sp, r4);
        fr2 = rdf32(sp + 0x10);
        fr3 = (f32)(s32)ret;
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054560);
        fr1 = rdf32(0x8c054564);
        fr0 = rdf32(sp + 0x10);
        fr2 = fr2 * fr3;
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr2;
        wrf32(sp + 4, fr2);
        r4 = rd32(sp + 8);
        fr6 = rdf32(r4);
        r4 += 4;
        fr5 = rdf32(r4);
        r4 += 4;
        fr6 = fr6 * fr3;
        fr4 = rdf32(r4);
        fr5 = fr5 * fr3;
        fr4 = fr4 * fr3;
        wrf32(r12 + 0xac, fr4);
        wrf32(r12 + 0xa8, fr5);
        wrf32(r12 + 0xa4, fr6);
    }

    /* 8c0544c0 */
    fr3 = rdf32(r12 + 0xbc);
    if (fr3 == 0.0f) {
        /* 8c054504 */
        wr32(r12 + 0xb8, rd32(r12 + 0xb4));
    } else {
        /* 8c0544ca */
        fr3 = (f32)(s32)rd32(r12 + 0xb4);
        sp -= 4;
        wrf32(sp, fr3);
        ret = call_8c068220(sp, r4);
        fr3 = (f32)(s32)ret;
        fr2 = rdf32(r12 + 0xbc);
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054560);
        fr1 = rdf32(0x8c054564);
        fr2 = fr2 * fr3;
        fr3 = rdf32(sp);
        sp += 4;
        fr0 = rdf32(r12 + 0xbc);
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr3 * fr2;
        wr32(r12 + 0xb8, (u32)sh4_ftrc(fr3));
    }

    /* 8c05450c */
    fr3 = rdf32(r12 + 0xc8);
    if (fr3 == 0.0f) {
        /* 8c054568 */
        wr32(r12 + 0xc4, rd32(r12 + 0xc0));
    } else {
        /* 8c054516 */
        fr3 = (f32)(s32)rd32(r12 + 0xc0);
        sp -= 4;
        wrf32(sp, fr3);
        ret = call_8c068220(sp, r4);
        fr3 = (f32)(s32)ret;
        fr2 = rdf32(r12 + 0xc8);
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054560);
        fr1 = rdf32(0x8c054564);
        fr2 = fr2 * fr3;
        fr3 = rdf32(sp);
        sp += 4;
        fr0 = rdf32(r12 + 0xc8);
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr3 * fr2;
        wr32(r12 + 0xc4, (u32)sh4_ftrc(fr3));
    }

    /* 8c054570 */
    fr3 = rdf32(r12 + 0xd4);
    if (fr3 == 0.0f) {
        /* 8c0545b4 */
        wr32(r12 + 0xd0, rd32(r12 + 0xcc));
    } else {
        /* 8c05457a */
        fr3 = (f32)(s32)rd32(r12 + 0xcc);
        sp -= 4;
        wrf32(sp, fr3);
        ret = call_8c068220(sp, r4);
        fr3 = (f32)(s32)ret;
        fr2 = rdf32(r12 + 0xd4);
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054680);
        fr1 = rdf32(0x8c054684);
        fr2 = fr2 * fr3;
        fr3 = rdf32(sp);
        sp += 4;
        fr0 = rdf32(r12 + 0xd4);
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr3 * fr2;
        wr32(r12 + 0xd0, (u32)sh4_ftrc(fr3));
    }

    /* 8c0545bc */
    fr3 = rdf32(r12 + 0xe0);
    if (fr3 == 0.0f) {
        /* 8c054600 */
        wr32(r12 + 0xdc, rd32(r12 + 0xd8));
    } else {
        /* 8c0545c6 */
        fr3 = (f32)(s32)rd32(r12 + 0xd8);
        sp -= 4;
        wrf32(sp, fr3);
        ret = call_8c068220(sp, r4);
        fr3 = (f32)(s32)ret;
        fr2 = rdf32(r12 + 0xe0);
        fr2 = fr2 * fr3;
        fr3 = rdf32(0x8c054680);
        fr1 = rdf32(0x8c054684);
        fr2 = fr2 * fr3;
        fr3 = rdf32(sp);
        sp += 4;
        fr0 = rdf32(r12 + 0xe0);
        fr0 = fr0 * fr1;
        fr2 = fr2 - fr0;
        fr0 = 1.0f;
        fr2 = fr2 + fr0;
        fr3 = fr3 * fr2;
        wr32(r12 + 0xdc, (u32)sh4_ftrc(fr3));
    }
}
