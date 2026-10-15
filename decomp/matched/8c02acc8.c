#include "tc_rt.h"

/* s[k] is the word at @(4k,r15) when the call is made; sp is r15 at that point. */
static void fill_stack(TcArgs *a, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(sp + 4 * k);
    }
}

static void call_abfc(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fill_stack(&a, sp);
    tc_call(0x8c02abfc, &a);
}

static void call_0286ee(u32 sp, u32 r4, u32 r5)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    fill_stack(&a, sp);
    tc_call(0x8c0286ee, &a);
}

static void call_052568(u32 sp, u32 r4, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fill_stack(&a, sp);
    tc_call(0x8c052568, &a);
}

static void call_052c78(u32 sp, u32 r4, u32 r5, u32 r6, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    fill_stack(&a, sp);
    tc_call(0x8c052c78, &a);
}

void fn_8c02acc8(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    /* r15 in the body: entry 0x8cffe000, minus 7 saved registers (0x1c) and the 0x2c frame */
    u32 fp = 0x8cffdfb8;
    f32 f0 = param_fr4;
    f32 f4 = param_fr5;
    f32 f8 = rdf32(0x8c02af88);
    f32 p8c = rdf32(0x8c02af8c);
    f32 p94 = rdf32(0x8c02af94);
    f32 fi;
    f32 fj;
    f32 f10;
    f32 fx;
    f32 v1;
    f32 v2;
    f32 v3;
    u32 i;
    u32 j;
    u32 t;
    s32 cnt;

    wrf32(fp + 0x00, f0);
    wrf32(fp + 0x04, f4);
    wrf32(fp + 0x08, f8);
    wrf32(fp + 0x20, p8c);
    wr32(0x8c0d35cc, 1);
    wr8(fp + 0x29, 0);
    wr8(fp + 0x28, 0x41);
    wr32(fp + 0x14, 0);

    for (i = 0; i < 5; i++) {
        fi = (f32)i;
        f10 = f0 + p94 * fi;
        f10 = f10 + p8c;
        wrf32(fp + 0x10, f10);
        wr32(fp + 0x0c, 7 * i);
        for (j = 0; j < 7; j++) {
            fj = (f32)j;
            fx = fj * p94;
            fx = fx - f0;
            fx = fx + f8;
            wr32(fp - 4, fp + 0x28); /* mov.l r13,@-r15 */
            call_abfc(fp - 4, param_r4, param_r5, 7 * i + j, 1, fx, f10, f4);
            cnt = (s32)(s8)rd8(fp + 0x28) + 1;
            wr8(fp + 0x28, (u8)cnt);
            if ((s32)(s8)rd8(fp + 0x28) > 0x5a) {
                wr8(fp + 0x28, 0x30);
            }
        }
        wr32(fp + 0x14, i + 1);
    }

    fi = (f32)i;
    v1 = f0 + p94 * fi;
    v1 = v1 + p8c;
    wrf32(fp + 0x1c, v1);
    v2 = f8 - f0;
    wrf32(fp + 0x18, v2);

    wr32(fp - 4, 0x8c09f988);
    call_abfc(fp - 4, param_r4, param_r5, 0x23, 1, v2, v1, f4);

    wr32(fp - 8, 0x8c09f98c);
    call_abfc(fp - 8, param_r4, param_r5, 0x24, 1, v2 + p94, v1, f4);

    wr32(fp - 12, 0x8c09f990);
    call_abfc(fp - 12, param_r4, param_r5, 0x25, 1, v2 + rdf32(0x8c02afa4), v1, f4);

    wr32(fp - 16, 0x8c09f994);
    call_abfc(fp - 16, param_r4, param_r5, 0x26, 1, v2 + p8c, v1, f4);

    wr32(fp - 20, rd32(0x8c0d3870));
    call_abfc(fp - 20, param_r4, param_r5, 0x27, 0, v2 + rdf32(0x8c02afb0), v1, f4);

    v3 = f0 + rdf32(0x8c02afb4);
    wrf32(fp + 0x24, v3);

    for (t = 0; t < 3; t++) {
        if (t == rd32(0x8c0a61a0) && rd32(0x8c0a61a4) != 0x27) {
            call_0286ee(fp, rd32(0x8c0a5a64), param_r5);
        } else {
            call_0286ee(fp, rd32(0x8c0a5a64), param_r4);
        }
        call_052568(fp, rd32(0x8c0a5a64), rdf32(0x8c02b074), 0.0f, 0.0f);
        fj = (f32)t;
        wr8(fp + 0x28, rd8(0x8c0a61a8 + t));
        fx = fj * rdf32(0x8c02b07c);
        fx = fx - f0;
        fx = fx + rdf32(0x8c02b080);
        call_052c78(fp, 0, 1, fp + 0x28, fx, v3, f4);
    }
}
