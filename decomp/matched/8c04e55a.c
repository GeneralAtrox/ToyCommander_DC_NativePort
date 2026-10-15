#include "tc_rt.h"

/* One integer call. sp is the r15 the original has at the call, so s[i] is the word at @(4*i,r15):
 * the callee's stack argument area. The stack words are read from guest memory, which the function
 * has already written in the same places as the original. */
static u32 call_sp(u32 target, u32 sp, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs args = {{a4, a5, a6, a7}, {0}, {0}};
    u32 i;

    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    return tc_call(target, &args);
}

/* Error report: the original pushes r12 (param_1) and the message at @-r15, then calls
 * 0x8c06829c with r4 = r8 = 0x8c0dfb54 and the message as its stack argument s0. */
static void report(u32 frame, u32 param_1, u32 msg)
{
    u32 sp = frame - 8u;

    wr32(frame - 4u, param_1);
    wr32(sp, msg);
    call_sp(0x8c06829c, sp, 0x8c0dfb54u, 0, 0, 0);
}

s32 fn_8c04e55a(u32 param_1)
{
    /* r15 after the prologue. Locals: @(0) iVar6/h/uVar8, @(4) uVar10, @(8) 0, @(0xc) uVar9,
     * @(0x10) local_28, @(0x14) local_24, @(0x18) local_20 (s16). */
    u32 frame = 0x8cffdfc8u;
    s32 iVar6;
    u32 size;
    u32 ptr;
    u32 uVar8;
    u32 uVar9;
    u32 uVar10;
    u32 h;
    u32 r;
    s32 disp;

    if (rd32(0x8c0dfb4c) == 0) {
        return 0;
    }
    iVar6 = (s32)call_sp(0x8c04e2b2, frame, param_1, 0, 0, 0);
    wr32(frame, (u32)iVar6);
    if (iVar6 == -1) {
        wr32(0x8c0dfb50, 2);
        report(frame, param_1, 0x8c0a0248u);
        wr32(0x8c0fc0bc, 0);
        return 0;
    }

    size = rd32(rd32(0x8c0dfb40) + ((u32)iVar6 << 3) + 4u);
    wr32(0x8c0fc0bc, size);
    if (size == 0) {
        wr32(0x8c0dfb50, 2);
        report(frame, param_1, 0x8c0a0248u);
        return 0;
    }

    ptr = call_sp(0x8c04f0cc, frame, 0x805u + size, 0, 0, 0);
    if (ptr == 0) {
        wr32(0x8c0dfb50, 1);
        report(frame, param_1, 0x8c0a02d8u);
        wr32(0x8c0fc0bc, 0);
        return 0;
    }

    uVar9 = rd32(0x8c0a7588);
    wr32(frame + 0xcu, uVar9);
    wr32(0x8c0a7588, 0);
    wr32(frame + 8u, 0);
    uVar10 = rd32(rd32(0x8c0dfb44) + ((u32)iVar6 << 2));
    wr32(frame + 4u, uVar10);
    h = rd32(0x8c0dfb4c);
    wr32(frame, h);
    if (rd32(0x8c0a758c) != 0) {
        call_sp(0x8c04db8c, frame, h, uVar10, 0, 0);
    } else {
        call_sp(0x8c04f89c, frame, h, uVar10, 0, 0);
    }

    call_sp(0x8c04cfac, frame, rd32(0x8c0dfb4c), frame + 0x10u, 10, 0);
    h = rd32(0x8c0dfb4c);
    disp = (s16)rd16(frame + 0x18u);

    if (disp == 0) {
        r = call_sp(0x8c04cfac, frame, h, ptr, rd32(0x8c0fc0bc), 0);
        wr32(0x8c0a7588, rd32(frame + 0xcu));
        if (r == rd32(0x8c0fc0bc)) {
            return (s32)ptr;
        }
        wr32(0x8c0dfb50, 7);
        report(frame, param_1, 0x8c0a0288u);
    } else if (disp == 1 || disp == 2) {
        uVar8 = ((rd32(frame + 0x10u) + ptr) - rd32(frame + 0x14u) + 0x800u + 3u) & 0xfffffffcu;
        wr32(frame, uVar8);
        r = call_sp(0x8c04cfac, frame, h, uVar8, rd32(frame + 0x14u), 0);
        wr32(0x8c0a7588, rd32(frame + 0xcu));
        if (r == rd32(frame + 0x14u)) {
            call_sp(0x8c04c928, frame, ptr, rd32(frame), rd32(frame + 0x10u),
                    (u32)((s32)(s16)rd16(frame + 0x18u) + 1));
            return (s32)ptr;
        }
        wr32(0x8c0dfb50, 7);
        report(frame, param_1, 0x8c0a0288u);
    }

    call_sp(0x8c04f102, frame, ptr, 0, 0, 0);
    wr32(0x8c0fc0bc, 0);
    return 0;
}
