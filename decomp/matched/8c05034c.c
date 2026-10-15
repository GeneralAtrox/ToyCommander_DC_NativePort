#include "tc_rt.h"

/* Stores the four stack argument words the callee sees at sp..sp+28. */
static void fill_stack(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

/* 0x8c04ffe4: r4 = type, returns the byte size of the record. */
static u32 call_size(u32 type, u32 sp)
{
    TcArgs args = {0};

    args.r[0] = type;
    fill_stack(&args, sp);
    return tc_call(0x8c04ffe4, &args);
}

/* Indirect call through the global at 0x8c0a76e4: target(p[0], p[1], p[2]). */
static void call_handler(u32 target, u32 p, u32 sp)
{
    TcArgs args = {0};

    args.r[0] = rd32(p);
    args.r[1] = rd32(p + 4);
    args.r[2] = rd32(p + 8);
    args.r[3] = sp + 8;
    fill_stack(&args, sp);
    (void)tc_call(target, &args);
}

u32 fn_8c05034c(u32 param_r4, u32 param_r5)
{
    TcArgs args = {0};
    u32 frame = 0x8cffdfd8; /* r15 after the prologue: 0x8cffe000 - 40 */
    u32 p;
    u32 t;
    u32 n;

    if (rd32(0x8c0a76e4) == 0) {
        return 0;
    }

    /* local_28 at frame+0, local_24 at frame+4, auStack_20 at frame+8. */
    wr32(frame - 4, frame + 4);
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = frame;
    args.r[3] = frame + 8;
    fill_stack(&args, frame - 4);
    p = tc_call(0x8c04ff54, &args);

    wr32(frame + 4, 0);
    while (rd32(frame) != 0) {
        t = rd32(p);
        if (t == 1 || t == 2) {
            wr32(frame, 0);
        } else if (t == 100) {
            n = call_size(100, frame);
            p += n;
            wr32(frame, rd32(frame) - n);
        } else if (t == 202) {
            n = call_size(rd32(p), frame);
            if (rd32(0x8c0a76e4) != 0) {
                call_handler(rd32(0x8c0a76e4), p, frame);
            }
            p += n;
            wr32(frame + 4, rd32(frame + 4) | 0x20);
            wr32(frame, rd32(frame) - n);
        } else if (t == 200) {
            n = call_size(rd32(p), frame);
            if (rd32(0x8c0a76e4) != 0) {
                call_handler(rd32(0x8c0a76e4), p, frame);
            }
            p += n;
            wr32(frame + 4, rd32(frame + 4) | 0x40);
            wr32(frame, rd32(frame) - n);
        } else if (t == 203) {
            n = call_size(rd32(p), frame);
            if (rd32(0x8c0a76e4) != 0) {
                call_handler(rd32(0x8c0a76e4), p, frame);
            }
            p += n;
            wr32(frame + 4, rd32(frame + 4) | 0x80);
            wr32(frame, rd32(frame) - n);
        }
    }

    return rd32(frame + 4);
}
