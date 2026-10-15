#include "tc_rt.h"

/* exts.b: sign-extend the low byte of a register value. */
static u32 sext8(u32 v)
{
    return (v & 0x80u) != 0u ? (v | 0xffffff00u) : (v & 0xffu);
}

/* Case fold used by the matcher: minus 0x20 when bit 1 of the class table entry is set. */
static u32 fold_case(u32 v)
{
    if ((rd8(0x8c0a281cu + (v & 0xffu)) & 2u) != 0u) {
        return v - 0x20u;
    }
    return v;
}

/* One call to a guest function. r0..r3 are only read by SHC helpers, and sp is the caller's r15,
   whose words at sp..sp+28 are the callee's stack arguments. */
static u32 call_guest(u32 target, u32 sp, u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args;
    u32 k;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.rlo[0] = r0;
    args.rlo[1] = r1;
    args.rlo[2] = r2;
    args.rlo[3] = r3;
    for (k = 0; k < 8; k++) {
        args.fr[k] = 0.0f;
        args.s[k] = rd32(sp + 4u * k);
    }
    return tc_call(target, &args);
}

s32 fn_8c04dc3c(s32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 less 7 pushes (28 bytes) and the 264-byte frame */
    u32 sp = 0x8cffdedcu;
    u32 q = param_2;    /* r13 */
    s32 i = param_1;    /* r10 */
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 pat = 0;
    u32 t = 0;

    if (i < 0) {
        return -1;
    }

loop_cond:
    r5 = 0x8c0df934u;
    r4 = rd32(r5);
    if (i >= (s32)rd32(r4)) {
        return -1;
    }

    r6 = 0x2cu;
    r9 = r4 + 0x10u + 0x2cu * (u32)i;
    call_guest(0x8c067e88u, sp, sp + 8u, r9 + 0xau, 0x8c067e88u, r4 + 0x10u, r4, r5, r6, r7);

    r4 = 0x8c0df828u;
    r3 = rd32(r4);
    r2 = rd32(r3 + 4u);
    if (rd32(r5) == r2 && rd8(sp + 8u) == 0x2e) {
        goto next_i;
    }

    if (rd32(0x8c0df930u) != 0u) {
        r4 = sp + 8u;
        r5 = 0x2eu;
        t = call_guest(0x8c068304u, sp, 0u, 0u, 0u, 0u, r4, r5, r6, r7);
        if (t == 0u) {
            r5 = 0x8c0a0228u;
            call_guest(0x8c0682e4u, sp, 0u, 0u, 0u, 0u, r4, r5, r6, r7);
        }
    }

    wr32(sp + 4u, 0x8c0df830u);
    r11 = sp + 8u;

top:
    pat = rd32(sp + 4u);
    r5 = 0u;
    r8 = 1u;
    wr32(sp + 4u, pat + 1u);
    r12 = sext8(rd8(pat));
    r4 = 2u;
    if (r12 != 0u) {
        goto charcase;
    }
    goto dda6;

charcase:
    r6 = 0x8c0a281cu;
    r7 = sext8(r12);
    r12 = fold_case(r7);
    r7 = sext8(r12);
    if (r7 == 0x3fu) {
        goto qmark;
    }
    if (r7 == 0x2au) {
        goto star;
    }
    goto literal;

qmark:
    r11 = r11 + 1u;
    goto top;

star:
    pat = rd32(sp + 4u);
    wr32(sp + 4u, pat + 1u);
    wr8(sp, rd8(pat));
    r7 = sext8(rd8(sp));
    r12 = fold_case(r7);
    r7 = sext8(r12);
    if (r7 == 0x2au || r7 == 0x3fu) {
        goto star;
    }
    goto star_end;

star_end:
    r12 = sext8(r12);
    if (r12 == 0u) {
        goto dda6;
    }

scan:
    r12 = sext8(rd8(r11));
    r11 = r11 + 1u;
    r3 = sext8(r12);
    if (r3 == 0u) {
        goto no_match;
    }
    r8 = sext8(r12);
    r3 = fold_case(r8);
    wr8(sp, (u8)r3);
    r3 = sext8(r3);
    if (r3 != r7) {
        goto scan;
    }
    goto top;

literal:
    r8 = sext8(rd8(r11));
    r11 = r11 + 1u;
    r12 = sext8(r8);
    r6 = sext8(fold_case(r12));
    if (r6 == r7) {
        goto top;
    }

no_match:
    r6 = r5;
    goto dda8;

dda6:
    r6 = r8;

dda8:
    if (r6 == 0u) {
        goto next_i;
    }

    r2 = (rd8(r9 + 8u) & 2u) != 0u ? 0x10u : 0u;
    r4 = 0xffffffffu;
    wr32(q, r2);
    wr32(q + 4u, r4);
    wr32(q + 8u, r4);
    wr32(q + 0xcu, r5);
    r3 = rd32(r9 + 4u);
    wr32(q + 0x10u, r3);
    call_guest(0x8c067e88u, sp, q + 0x14u, r9 + 0xau, 0x8c067e88u, r3, r4, r5, r6, r7);
    return i;

next_i:
    i = i + 1;
    goto loop_cond;
}
