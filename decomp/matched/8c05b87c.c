#include "tc_rt.h"

/* Copies n words of guest memory from src to dst, in ascending order. */
static void copy_words(u32 dst, u32 src, u32 n)
{
    u32 k;
    for (k = 0; k < n; k++) {
        wr32(dst + 4 * k, rd32(src + 4 * k));
    }
}

/* Fills s[0..7] with the words at the frame base sp, as they are at the call. */
static void fill_stack(TcArgs *args, u32 sp)
{
    u32 k;
    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

static void call_int(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs args = { { r4, r5, r6, r7 }, { fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    fill_stack(&args, sp);
    (void)tc_call(target, &args);
}

static void call_1498(u32 sp, u32 r4)
{
    TcArgs args = { { r4, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    fill_stack(&args, sp);
    (void)tc_callf(0x8c061498u, &args);
}

u32 fn_8c05b87c(s32 param_2)
{
    /* r15 after the prologue (0x8cffe000 - 0x60): frame base for the locals. */
    const u32 sp = 0x8cffdfa0u;
    /* Globals: 0x8c0fcfe0 holds a pointer, 0x8c0fc38c holds a table base. */
    const u32 ga = 0x8c0fcfe0u;
    const u32 gb = 0x8c0fc38cu;
    const u32 p = (u32)param_2;
    u32 q;
    u32 r13;
    u32 r11;
    u32 r10 = 0;
    u32 dst;
    u32 src;
    u32 t;
    u32 x;
    u32 cnt;
    s32 r5;
    s32 r9;
    s32 first = 1;
    s32 skip;
    f32 fr3;

    r13 = rd32(p + 0x48);
    wr32(p + 0x3c, rd32(ga));
    wr32(sp + 0x0c, rd32(gb));
    copy_words(sp + 0x14, r13, 12);
    fr3 = rdf32(r13 + 0x30);
    wrf32(sp + 0x04, fr3);
    call_int(0x8c06263au, sp, sp + 0x14, sp + 0x14, 0, 0, fr3);

    q = rd32(p + 0x34);
    wr32(sp, rd32(q + 0x04) + q);
    call_int(0x8c05b466u, sp, ga, sp, sp + 0x14, r13, rdf32(sp + 0x04));

    q = rd32(p + 0x34);
    wr32(sp, rd32(q + 0x3c) + q);
    r11 = rd32(q + 0x1c) + q;
    if (rd32(q + 0x40) != 0) {
        r10 = rd32(q + 0x44) + q;
        wr32(sp + 0x08, (rd32(q + 0x40) << 2) + r10);
    }
    wr32(sp + 0x10, rd32(q + 0x18));

    for (;;) {
        skip = 0;
        if (!first) {
            if (rd32(r11 + 0x1c) != 0 || rd32(r11 + 0x20) != 0) {
                copy_words(sp + 0x14, r13, 12);
                fr3 = rdf32(r13 + 0x30);
                wrf32(sp + 0x04, fr3);
                call_int(0x8c06263au, sp, sp + 0x14, sp + 0x14, 0, 0, fr3);
            } else {
                skip = 1;
            }
        }
        first = 0;
        if (!skip) {
            r9 = (s32)rd32(r11 + 0x1c);
            while (r9 > 0) {
                call_int(0x8c05b466u, sp, ga, sp, sp + 0x14, r13, rdf32(sp + 0x04));
                r9 = r9 - 1;
            }
            r9 = (s32)rd32(r11 + 0x20);
            if (r9 != 0) {
                call_1498(sp, sp + 0x14);
                call_int(0x8c06225cu, sp, sp + 0x0c, sp + 0x08, (u32)r9, 0, 0.0f);
            }
        }
        cnt = rd32(sp + 0x10) - 1;
        wr32(sp + 0x10, cnt);
        r11 = r11 + 0x24;
        r13 = r13 + 0x34;
        if ((s32)cnt <= 0) {
            break;
        }
    }

    q = rd32(p + 0x34);
    if (rd32(q + 0x40) != 0) {
        dst = rd32(ga);
        wr32(p + 0x44, dst);
        r5 = (s32)rd32(rd32(p + 0x34) + 0x40);
        if (r5 > 0) {
            do {
                src = rd32(p + 0x48) + (u32)rd16(r10 + 2) * 0x34u;
                copy_words(dst, src, 9);
                x = rd16(r10);
                t = rd32(gb) + x * 12u;
                wr32(dst + 0x24, rd32(t));
                wr32(dst + 0x28, rd32(t + 4));
                wr32(dst + 0x2c, rd32(t + 8));
                dst += 0x30;
                r10 += 4;
                r5 = r5 - 1;
            } while (r5 > 0);
        }
        wr32(ga, dst);
    }
    return 1;
}
