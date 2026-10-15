#include "tc_rt.h"

/* Calls a guest function with integer arguments in r4..r6. */
static u32 call_r(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs args = { { a0, a1, a2, 0 }, { 0 }, { 0 } };

    return tc_call(target, &args);
}

/* Calls a guest function with integer arguments in r4..r5 and returns its fr0. */
static f32 call_f(u32 target, u32 a0, u32 a1)
{
    TcArgs args = { { a0, a1, 0, 0 }, { 0 }, { 0 } };

    return tc_callf(target, &args);
}

/* Copies n 32-bit words from guest src to guest dst, in order. */
static void copy_words(u32 dst, u32 src, u32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        wr32(dst + 4 * i, rd32(src + 4 * i));
    }
}

u32 fn_8c037cd8(s32 param_1, s32 param_2)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (0x1c bytes) and then
       subtracts 0x4c, so the locals start at 0x8cffdf98. */
    u32 sp = 0x8cffdf98;
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 dst = rd32(p2 + 0x108);
    u32 src = rd32(p1 + 0x108);
    u32 r8 = 1;
    u32 key;
    u32 frame_word;
    u32 tgt;
    f32 fr0;
    f32 c;

    /* Save the 12 words at dst into the frame, then overwrite the first 9 with src's. */
    copy_words(sp + 0x1c, dst, 12);
    copy_words(dst, src, 9);

    key = rd32(rd32(p1 + 0x100));
    if (key == 10) {
        call_r(0x8c037936, src, sp + 0x10, 0);
        call_r(0x8c03579c, p2, 1, 0);
        call_r(0x8c037b22, dst, sp + 0x10, sp + 0x4);
        fr0 = call_f(0x8c047e82, p2, sp + 0x4);
        c = rdf32(0x8c037da0);
        if (fr0 > c) {
            r8 = 0;
        }
    } else if (key == 12 || key == 11) {
        call_r(0x8c037a4a, src, sp + 0x10, 0);
        call_r(0x8c03579c, p2, 1, 0);
        call_r(0x8c037c12, dst, sp + 0x10, 0);
    }

    if (r8 != 0 && call_r(0x8c0446e4, p2 + 0xa4, 0, 0) != 0 &&
        call_r(0x8c045998, p2, 0, 0) == 0) {
        frame_word = rd32(p1 + 0x108);
        wr32(sp, frame_word);
        tgt = rd32(p2 + 0x108);
        wr32(p2 + 0x68, rd32(p2 + 0x68) | 1);
        if ((rd32(p2 + 0x64) & 0x800000) != 0) {
            wr32(p2 + 0x64, rd32(p2 + 0x64) & 0xfeffffff);
        }
        call_r(0x8c0355a0, tgt + 0xa8, frame_word + 0xa8, 0);
        wr32(tgt + 0x114, rd32(tgt + 0x114) & 0xfffffffe);
        return 1;
    }

    /* Restore dst from the frame copy and make the two closing calls. */
    copy_words(dst, sp + 0x1c, 12);
    call_r(0x8c03579c, p2, 1, 0);
    call_r(0x8c0446e4, p2 + 0xa4, 0, 0);
    return 0;
}
