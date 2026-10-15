#include "tc_rt.h"

/* SH-4 fabs: clears the sign bit, so -0.0 becomes +0.0 and NaN keeps its payload. */
static f32 sh4_abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

void fn_8c01b6d4(s32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The 7 pushes and the 8-byte frame lie below it, so the
       two locals filled by 0x8c01b1b6 are at sp (fr1) and sp+4 (fr2). */
    const u32 sp = 0x8cffe000u - 0x24u;
    const u32 obj = (u32)param_3;
    const u32 elem = 0x8c0d5904u + (u32)param_2 * 620u;
    const u32 r13 = rd32(obj + 268u);
    const u32 r10 = r13 + 372u;
    const u32 r11 = rd32(elem + 528u);
    u32 t = 0u;
    u32 r5 = 0u;
    u32 do_call = 0u;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;

    /* bsr 0x8c01b1b6: r4 = elem, r5 = sp+4, r6 = sp */
    {
        TcArgs a = {0};
        a.r[0] = elem;
        a.r[1] = sp + 4u;
        a.r[2] = sp;
        tc_call(0x8c01b1b6u, &a);
    }
    /* jsr 0x8c03b33e: r4 = obj */
    {
        TcArgs a = {0};
        a.r[0] = obj;
        t = tc_call(0x8c03b33eu, &a);
    }

    if (t == 0u) {
        /* 0x8c01b7ce */
        wr32(obj + 100u, rd32(obj + 100u) & 0xfffdffffu);
        fr3 = rdf32(r11 + 16u);
        fr2 = rdf32(0x8c01b898u);
        fr3 = sh4_abs(fr3);
        if (fr2 > fr3) {
            /* 0x8c01b7e6 */
            wrf32(r13 + 352u, 0.0f);
        } else {
            /* 0x8c01b7ee */
            fr3 = rdf32(r11 + 16u);
            if (rd32(0x8c0a413cu) != 0u && rd32(0x8c0a72fcu) == 0u) {
                fr3 = -fr3;
            }
            wrf32(r13 + 352u, fr3);
        }
    } else {
        /* 0x8c01b710 */
        if ((rd32(obj + 100u) & 0x20000u) == 0u) {
            /* jsr 0x8c039c7a: r4 = obj */
            {
                TcArgs a = {0};
                a.r[0] = obj;
                tc_call(0x8c039c7au, &a);
            }
            /* jsr 0x8c014a74: r4 = r13+704, r5 = 0x8000, r6 = 0 */
            {
                TcArgs a = {0};
                a.r[0] = r13 + 704u;
                a.r[1] = 0x8000u;
                tc_call(0x8c014a74u, &a);
            }
            /* jsr 0x8c014a74: r4 = r13+724, r5 = 0x8000, r6 = 0 */
            {
                TcArgs a = {0};
                a.r[0] = r13 + 724u;
                a.r[1] = 0x8000u;
                tc_call(0x8c014a74u, &a);
            }
            wr32(obj + 100u, rd32(obj + 100u) | 0x20000u);
            wrf32(r13 + 352u, 0.0f);
            /* jsr 0x8c0497d4: r4 = obj */
            {
                TcArgs a = {0};
                a.r[0] = obj;
                tc_call(0x8c0497d4u, &a);
            }
        }
        /* 0x8c01b74e */
        fr3 = rdf32(r11 + 16u);
        fr2 = rdf32(0x8c01b794u);
        fr3 = sh4_abs(fr3);
        if (fr2 > fr3) {
            /* 0x8c01b75c */
            wrf32(r13 + 352u, 0.0f);
        } else {
            /* 0x8c01b764 */
            fr3 = rdf32(r11 + 16u);
            if (rd32(0x8c0a413cu) != 0u && rd32(0x8c0a72fcu) == 0u) {
                fr3 = -fr3;
            }
            wrf32(r13 + 352u, fr3);
        }
        /* 0x8c01b7c0 */
        fr3 = 0.0f;
        fr2 = rdf32(r13 + 352u);
        if (fr2 > fr3) {
            wrf32(r13 + 352u, 0.0f);
        }
    }

    /* 0x8c01b80e */
    if ((rd32(obj + 100u) & 0x8000u) != 0u) {
        /* 0x8c01b818 */
        r5 = rd32(r13 + 364u);
        if ((s32)r5 < 0) {
            r5 += 3u;
        }
        r5 = (u32)((s32)r5 >> 2);
        fr4 = 1.0f;
        do_call = 1u;
    } else {
        /* 0x8c01b82a */
        fr3 = 0.0f;
        fr2 = rdf32(sp + 4u);
        if (fr2 == fr3 && rdf32(sp) == fr3) {
            /* 0x8c01b83a */
            fr4 = 0.0f;
            r5 = rd32(r13 + 368u);
            do_call = 1u;
        } else if (fr2 > fr3) {
            /* 0x8c01b852 */
            fr2 = rdf32(r10 + 8u);
            if (fr2 > fr3 || rdf32(sp) != fr3) {
                /* 0x8c01b876 */
                r5 = rd32(r13 + 364u);
                if ((s32)r5 < 0) {
                    r5 += 1u;
                }
                r5 = (u32)((s32)r5 >> 1);
                fr4 = 0.0f;
            } else {
                /* 0x8c01b862 */
                r5 = rd32(r13 + 364u);
                if ((s32)r5 < 0) {
                    r5 += 1u;
                }
                r5 = (u32)((s32)r5 >> 1);
                fr4 = -rdf32(sp + 4u);
            }
            do_call = 1u;
        } else {
            /* 0x8c01b8a8 */
            fr1 = rdf32(sp);
            if (fr1 > fr3) {
                /* 0x8c01b8ae */
                fr3 = 0.0f;
                fr2 = rdf32(r10 + 8u);
                if (fr3 > fr2) {
                    /* 0x8c01b8ba */
                    r5 = rd32(r13 + 364u);
                    if ((s32)r5 < 0) {
                        r5 += 1u;
                    }
                    r5 = (u32)((s32)r5 >> 1);
                    fr4 = fr3;
                } else {
                    /* 0x8c01b8ca */
                    fr4 = rdf32(sp);
                    r5 = rd32(r13 + 364u);
                }
                do_call = 1u;
            }
        }
    }

    /* jsr 0x8c0147ac: r4 = r10, r5 = r5, fr4 = fr4 */
    if (do_call != 0u) {
        TcArgs a = {0};
        a.r[0] = r10;
        a.r[1] = r5;
        a.fr[0] = fr4;
        tc_call(0x8c0147acu, &a);
    }

    /* 0x8c01b8d4 */
    fr3 = rdf32(r11 + 12u);
    fr2 = rdf32(0x8c01b994u);
    fr3 = sh4_abs(fr3);
    if (fr2 > fr3) {
        /* 0x8c01b8e2 */
        fr3 = 0.0f;
    } else {
        /* 0x8c01b8e6 */
        fr3 = rdf32(r11 + 12u);
    }
    wrf32(r13 + 348u, fr3);
}
