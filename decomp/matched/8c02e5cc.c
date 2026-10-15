#include "tc_rt.h"

/* Calls a callee with r4..r7 and fr4..fr7 as the original sets them. The stack words
 * s0..s7 are read from guest memory at sp, the r15 value at the jsr. */
static void call_fn(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7,
                    f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a;
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    for (k = 4; k < 8; k++) {
        a.fr[k] = 0.0f;
    }
    for (k = 0; k < 8; k++) {
        a.s[k] = rd32(sp + 4 * k);
    }
    (void)tc_call(target, &a);
}

/* Word stored at @(0,r15) before each row: 0xffff6600 on the matching row, else 0xffffe700 (r9). */
static u32 flag_word(u32 row)
{
    u32 g;

    if (rd32(0x8c0a61b0u) != 0u) {
        return 0xffffe700u;
    }
    g = rd32(0x8c0a5af0u);
    if ((s32)g >= 0 && g == row) {
        return 0xffff6600u;
    }
    return 0xffffe700u;
}

void fn_8c02e5cc(void)
{
    u32 fb;   /* frame base: r15 after the prologue (0x8cffe000 - 0x6c) */
    u32 sp;   /* r15 */
    u32 buf;  /* r12 = fb + 0x30 */
    u32 r11;  /* row index */
    u32 v;    /* table row index, kept at @(0x2c,r15) */
    u32 p;    /* 0x8c0c902c + 80 * v */
    u32 mac;  /* MACL = 50 * r11 */
    u32 x;
    u32 t;
    s32 fpul;
    f32 fr2;
    f32 fr3;

    /* prologue: the pushes of r8..r13 and PR are not modelled; add #-0x50,r15 */
    fb = 0x8cffe000u - 0x6cu;
    sp = fb;

    /* 8c02e5dc..8c02e5fe */
    sp -= 4u;
    wr32(sp, 0u);
    sp -= 4u;
    wr32(sp, 0xff11429eu);
    call_fn(0x8c02872cu, sp, rd32(0x8c0d3cb8u), 0u, 1u, 0xffffe700u,
            1.0f, rdf32(0x8c02e6e8u), rdf32(0x8c02e6e4u), rdf32(0x8c02e6e0u));

    /* 8c02e602..8c02e608 */
    call_fn(0x8c028e94u, sp, 0x2aaau, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

    /* 8c02e60a..8c02e64a */
    sp -= 4u;
    wr32(sp, 4000u);
    fr3 = rdf32(0x8c0fc434u);
    fpul = sh4_ftrc(fr3);
    call_fn(0x8c0299a4u, sp, 0u, 200u, 250u, (u32)fpul - 200u, 0.0f, 0.0f, 0.0f, 0.0f);

    /* 8c02e626..8c02e650 */
    v = rd32(0x8c0a76c4u);
    call_fn(0x8c062ca0u, sp, 0x8c0cdc1cu, 20u * v, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    call_fn(0x8c061180u, sp, 0x8c0cdc40u, 4000u, 0u, 0u, rdf32(0x8c02e70cu), 0.0f, 0.0f, 0.0f);
    call_fn(0x8c028f6au, sp, 0x8c0cdc1cu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

    /* 8c02e654..8c02e66e */
    sp -= 4u;
    wr32(sp, 4000u);
    fr3 = rdf32(0x8c0fc434u);
    fpul = sh4_ftrc(fr3);
    call_fn(0x8c0299a4u, sp, 400u, 200u, 250u, (u32)fpul - 200u, 0.0f, 0.0f, 0.0f, 0.0f);
    sp += 16u;

    /* 8c02e670..8c02e68a */
    call_fn(0x8c061180u, sp, 0x8c0cdc40u, 4000u, 8000u, 0u, rdf32(0x8c02e70cu), 0.0f, 0.0f, 0.0f);
    call_fn(0x8c028f6au, sp, 0x8c0cdc1cu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

    /* 8c02e68a..8c02e740: [0x8c0a61b0] selects the value for the row index */
    if (rd32(0x8c0a61b0u) != 0u) {
        /* 8c02e692..8c02e6b8 */
        call_fn(0x8c028f9au, sp, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 0u,
                rdf32(0x8c02e728u), 0.0f, 0.0f, 0.0f);
        if ((s32)rd32(0x8c0a61b0u) > 1) {
            /* 8c02e6aa: then 8c02e74e subtracts 1 */
            v = rd32(0x8c0d20a4u) * 8u + rd32(0x8c0d20a8u) - 1u;
        } else {
            /* 8c02e6ba: no subtraction */
            v = rd32(0x8c0a5abcu) * 8u + rd32(0x8c0a5a78u);
        }
    } else {
        /* 8c02e740: then 8c02e74e subtracts 1 */
        v = rd32(0x8c0a5e58u) * 8u + rd32(0x8c0a5e54u) - 1u;
    }

    /* 8c02e752..8c02e766: the row index must be in 0..87 */
    wr32(sp + 0x2cu, v);
    if ((s32)v < 0 || (s32)v >= 88) {
        goto done;
    }

    /* 8c02e768..8c02e7a2 */
    sp -= 4u;
    wr32(sp, 1u);
    sp -= 4u;
    wr32(sp, 0xff11429eu);
    v = rd32(sp + 0x34u);
    p = 0x8c0c902cu + 80u * v;
    wr32(sp + 0x18u, p);
    call_fn(0x8c02872cu, sp, rd32(0x8c0d35dcu + 4u * rd32(p)), 0u, 1u, 0xffffe700u,
            rdf32(0x8c02e9a4u), rdf32(0x8c02e998u), rdf32(0x8c02e994u), rdf32(0x8c02e990u));
    sp += 8u;

    /* 8c02e7a4..8c02e7ac */
    buf = sp + 0x30u;
    r11 = 0u;

    /* rows 0..3 (8c02e7ae..8c02eb82): the loop runs while r11 < 1 */
    do {
        /* row 0: 8c02e7ae..8c02e888 */
        wr32(sp, flag_word(r11));
        sp -= 4u;
        wr32(sp, r11 + 1u);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mac = 50u * r11;
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        fpul = (s32)mac;
        fr2 = rdf32(0x8c02e9c0u);
        fr3 = (f32)fpul;
        fr3 = fr3 + fr2;
        wrf32(sp + 0x28u, fr3);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x10u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9c4u), fr3, rdf32(0x8c02e990u));
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        x = rd32(sp + 0x28u);
        wr32(sp + 0x2cu, r11 << 2);
        call_fn(0x8c02872cu, sp, x + 56u + (r11 << 2), 0u, 0u, rd32(sp + 0x18u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9ccu), rdf32(sp + 0x30u), rdf32(0x8c02e990u));
        x = rd32(sp + 0x28u) + 36u + (r11 << 2);
        call_fn(0x8c0163a4u, sp, rd32(x), sp + 0x1cu, sp + 0x20u, sp + 0x24u, 0.0f, 0.0f, 0.0f, 0.0f);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        sp -= 4u;
        wr32(sp, 0x8c09fa18u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x30u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9d8u), rdf32(sp + 0x48u), rdf32(0x8c02e990u));
        sp += 48u;
        r11 += 1u;

        /* row 1: 8c02e894..8c02e968 */
        wr32(sp, flag_word(r11));
        sp -= 4u;
        wr32(sp, r11 + 1u);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mac = 50u * r11;
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        fpul = (s32)mac;
        fr2 = rdf32(0x8c02e9c0u);
        fr3 = (f32)fpul;
        fr3 = fr3 + fr2;
        wrf32(sp + 0x30u, fr3);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x10u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9c4u), fr3, rdf32(0x8c02e990u));
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        x = rd32(sp + 0x28u);
        wr32(sp + 0x2cu, r11 << 2);
        call_fn(0x8c02872cu, sp, x + 56u + (r11 << 2), 0u, 0u, rd32(sp + 0x18u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9ccu), rdf32(sp + 0x38u), rdf32(0x8c02e990u));
        x = rd32(sp + 0x28u) + 36u + (r11 << 2);
        call_fn(0x8c0163a4u, sp, rd32(x), sp + 0x1cu, sp + 0x20u, sp + 0x24u, 0.0f, 0.0f, 0.0f, 0.0f);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        sp -= 4u;
        wr32(sp, 0x8c09fa18u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x30u),
                rdf32(0x8c02e9c8u), rdf32(0x8c02e9d8u), rdf32(sp + 0x50u), rdf32(0x8c02e990u));
        sp += 48u;
        r11 += 1u;

        /* row 2: 8c02e972..8c02ea9c */
        wr32(sp, flag_word(r11));
        sp -= 4u;
        wr32(sp, r11 + 1u);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mac = 50u * r11;
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        fpul = (s32)mac;
        fr2 = rdf32(0x8c02ebb4u);
        fr3 = (f32)fpul;
        fr3 = fr3 + fr2;
        wrf32(sp + 0x2cu, fr3);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x10u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebb8u), fr3, rdf32(0x8c02ebb0u));
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        x = rd32(sp + 0x28u);
        wr32(sp + 0x2cu, r11 << 2);
        call_fn(0x8c02872cu, sp, x + 56u + (r11 << 2), 0u, 0u, rd32(sp + 0x18u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebc4u), rdf32(sp + 0x34u), rdf32(0x8c02ebb0u));
        x = rd32(sp + 0x28u) + 36u + (r11 << 2);
        call_fn(0x8c0163a4u, sp, rd32(x), sp + 0x1cu, sp + 0x20u, sp + 0x24u, 0.0f, 0.0f, 0.0f, 0.0f);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        sp -= 4u;
        wr32(sp, 0x8c09fa18u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x30u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebd0u), rdf32(sp + 0x4cu), rdf32(0x8c02ebb0u));
        sp += 48u;
        r11 += 1u;

        /* row 3: 8c02eaa6..8c02eb78 */
        wr32(sp, flag_word(r11));
        sp -= 4u;
        wr32(sp, r11 + 1u);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mac = 50u * r11;
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        fpul = (s32)mac;
        fr2 = rdf32(0x8c02ebb4u);
        fr3 = (f32)fpul;
        fr3 = fr3 + fr2;
        wrf32(sp + 0x34u, fr3);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x10u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebb8u), fr3, rdf32(0x8c02ebb0u));
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        x = rd32(sp + 0x28u);
        wr32(sp + 0x2cu, r11 << 2);
        call_fn(0x8c02872cu, sp, x + 56u + (r11 << 2), 0u, 0u, rd32(sp + 0x18u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebc4u), rdf32(sp + 0x3cu), rdf32(0x8c02ebb0u));
        x = rd32(sp + 0x28u) + 36u + (r11 << 2);
        call_fn(0x8c0163a4u, sp, rd32(x), sp + 0x1cu, sp + 0x20u, sp + 0x24u, 0.0f, 0.0f, 0.0f, 0.0f);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        sp -= 4u;
        wr32(sp, 0x8c09fa18u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x30u),
                rdf32(0x8c02ebbcu), rdf32(0x8c02ebd0u), rdf32(sp + 0x54u), rdf32(0x8c02ebb0u));
        sp += 48u;
        r11 += 1u;
    } while (r11 < 1u);

    /* row 4: 8c02eb86..8c02ec9e, runs while r11 < 5 */
    while (r11 < 5u) {
        wr32(sp, flag_word(r11));
        sp -= 4u;
        wr32(sp, r11 + 1u);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        mac = 50u * r11;
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        fpul = (s32)mac;
        fr2 = rdf32(0x8c02ed38u);
        fr3 = (f32)fpul;
        fr3 = fr3 + fr2;
        wrf32(sp + 0x38u, fr3);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x10u),
                rdf32(0x8c02ed40u), rdf32(0x8c02ed3cu), fr3, rdf32(0x8c02ed34u));
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        x = rd32(sp + 0x28u);
        wr32(sp + 0x2cu, r11 << 2);
        call_fn(0x8c02872cu, sp, x + 56u + (r11 << 2), 0u, 0u, rd32(sp + 0x18u),
                rdf32(0x8c02ed40u), rdf32(0x8c02ed48u), rdf32(sp + 0x40u), rdf32(0x8c02ed34u));
        x = rd32(sp + 0x28u) + 36u + (r11 << 2);
        call_fn(0x8c0163a4u, sp, rd32(x), sp + 0x1cu, sp + 0x20u, sp + 0x24u, 0.0f, 0.0f, 0.0f, 0.0f);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        t = rd32(sp + 0x24u);
        sp -= 4u;
        wr32(sp, t);
        sp -= 4u;
        wr32(sp, 0x8c09fa18u);
        call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        sp -= 4u;
        wr32(sp, 1u);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        call_fn(0x8c02872cu, sp, buf, 0u, 0u, rd32(sp + 0x30u),
                rdf32(0x8c02ed40u), rdf32(0x8c02ed54u), rdf32(sp + 0x58u), rdf32(0x8c02ed34u));
        sp += 48u;
        r11 += 1u;
    }

    /* 8c02ecac: tail */
    v = rd32(sp + 0x2cu);
    p = 0x8c0c902cu + 80u * v;
    if (rd32(p + 0x20u) == 0u) {
        goto done;
    }
    call_fn(0x8c0163a4u, sp, rd32(p + 0x20u), sp + 4u, sp + 8u, sp + 12u, 0.0f, 0.0f, 0.0f, 0.0f);
    t = rd32(sp + 0xcu);
    sp -= 4u;
    wr32(sp, t);
    t = rd32(sp + 0xcu);
    sp -= 4u;
    wr32(sp, t);
    t = rd32(sp + 0xcu);
    sp -= 4u;
    wr32(sp, t);
    t = rd32(0x8c0d3760u);
    sp -= 4u;
    wr32(sp, t);
    sp -= 4u;
    wr32(sp, 0x8c09fa28u);
    call_fn(0x8c06829cu, sp, buf, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    mac = 50u * r11;
    sp -= 4u;
    wr32(sp, 1u);
    sp -= 4u;
    wr32(sp, 0xff11429eu);
    fpul = (s32)mac;
    fr2 = rdf32(0x8c02ed38u);
    fr3 = (f32)fpul;
    fr2 = fr3 + fr2;
    call_fn(0x8c02872cu, sp, buf, 0u, 1u, 0xffff6600u,
            rdf32(0x8c02ed40u), rdf32(0x8c02ed68u), fr2, rdf32(0x8c02ed34u));
    sp += 28u;

done:
    ;
}
