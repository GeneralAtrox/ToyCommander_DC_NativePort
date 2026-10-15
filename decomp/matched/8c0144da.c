#include "tc_rt.h"

/* One call to a guest function. r15_at_call is the r15 value at the jsr/bsr, so s0..s7 are the words above it. */
static u32 call_fn(u32 target, u32 r15_at_call, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4)
{
    TcArgs args;
    u32 i;

    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(r15_at_call + 4u * i);
    }
    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    args.fr[0] = f4;
    return tc_call(target, &args);
}

u32 fn_8c0144da(s32 param_r4)
{
    u32 r10 = (u32)param_r4;
    u32 sp = 0x8cffe000u - 48u; /* r15 after the prologue; locals are guest memory at sp+0..sp+0x13 */
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9 = 0u;
    u32 r12;
    u32 r13;
    u32 g1;
    u32 g2;
    u32 cnt;
    u32 ret;
    f32 fr2;
    f32 fr3;

    r4 = rd32(r10 + 0x210u);
    r12 = rd32(r4 + 4u);
    fr2 = rdf32(r4 + 0x18u);
    fr3 = rdf32(0x8c014594u); /* threshold literal from the literal pool (mova + fmov.s @r0,fr3) */
    r5 = (fr2 > fr3) ? 1u : 0u;
    g1 = rd32(0x8c0a40a0u);
    if (g1 != 0u) {
        if (r5 == 0u) {
            goto L516;
        }
        g2 = rd32(0x8c0a76c4u);
        if (g2 > g1) {
            goto L516;
        }
        if (r12 == 0u) {
            return 1u;
        }
    } else if (r5 == 0u) {
        return 0u;
    }

    r13 = 0x8c0c6bf0u;
    (void)call_fn(0x8c0681c4u, sp, r13, r13 + 4u, 0x14u, 0u, 0.0f);
    wr32(r13 + 0x14u, r12);
    cnt = rd32(0x8c0c6c08u);
    if ((s32)cnt >= 6) {
        wr32(sp + 8u, r13);
    } else {
        cnt = cnt + 1u;
        wr32(0x8c0c6c08u, cnt);
        wr32(sp + 8u, r13 + ((6u - cnt) << 2));
    }
    r9 = 0u;
    r13 = 1u;
    wr32(sp + 0x10u, 0u);
    wr32(sp + 0u, 0u);
    wr32(sp + 4u, rd32(0x8c0c6c08u) << 2);

L566:
    r5 = (rd32(sp + 0u) << 2) + 0x8c0a3f08u;
    r6 = rd32(sp + 4u);
    r4 = rd32(sp + 8u);
    ret = call_fn(0x8c068190u, sp, r4, r5, r6, 0u, 0.0f);
    if (ret != 0u) {
        goto L5b4;
    }
    if (rd32(0x8c0c6c08u) == 6u) {
        goto L5e4;
    }
    wr32(sp + 0x10u, r13);
    goto L5c2;

L5b4:
    r9 = r9 + 1u;
    wr32(sp + 0u, rd32(sp + 0u) + 6u);
    if (r9 < 17u) {
        goto L566;
    }

L5c2:
    if (rd32(sp + 0x10u) == 0u) {
        goto L516;
    }
    g1 = rd32(0x8c0a76c4u) + 1500u;
    wr32(0x8c0a40a0u, g1);
    return 1u;

L516:
    wr32(0x8c0a40a0u, 0u);
    (void)call_fn(0x8c014390u, sp, 0u, 0u, 0u, 0u, 0.0f);
    return 0u;

L5e4:
    wr32(0x8c0a40a0u, 0u);
    (void)call_fn(0x8c014390u, sp, 0u, 0u, 0u, 0u, 0.0f);
    r5 = rd32(0x8c0a4110u);
    r6 = 8u;
    r7 = rd32(0x8c0a5b68u);
    r4 = 0u;

    switch (r9) {
    case 0:
        if ((r5 & r6) != 0u && (r5 & 0x10u) != 0u) {
            r12 = rd32(r10 + 0x84u);
            (void)call_fn(0x8c010ae8u, sp, r12, 0x63u, r6, r7, 0.0f);
            (void)call_fn(0x8c010b38u, sp, r12, 0x63u, r6, r7, 0.0f);
            (void)call_fn(0x8c010b74u, sp, r12, 0x63u, r6, r7, 0.0f);
            r4 = r13;
        }
        break;
    case 1:
        if ((r5 & r6) != 0u && (r5 & 0x10u) != 0u) {
            (void)call_fn(0x8c010a58u, sp, rd32(r10 + 0x84u), r5, r6, r7, 0.0f);
            r4 = r13;
        }
        break;
    case 2:
        if ((r5 & r6) != 0u && (r5 & 0x10u) != 0u) {
            (void)call_fn(0x8c010a86u, sp, rd32(r10 + 0x84u), r5, r6, r7, 0.0f);
            r4 = r13;
        }
        break;
    case 3:
        if ((r5 & r6) != 0u && (r5 & 0x10u) != 0u) {
            (void)call_fn(0x8c010c4cu, sp, rd32(r10 + 0x84u), r5, r6, r7, 0.0f);
            r4 = r13;
        }
        break;
    case 4:
        if ((r5 & r6) != 0u && (r5 & 0x10u) != 0u) {
            (void)call_fn(0x8c010bb0u, sp, rd32(r10 + 0x84u), r5, r6, r7, 0.0f);
            r4 = r13;
        }
        break;
    case 5:
        (void)call_fn(0x8c02259au, sp, r4, r5, r6, r7, 0.0f);
        r4 = r13;
        break;
    case 6:
        if (r7 != 0u) {
            wr32(0x8c0a40a4u, r13);
            r4 = r13;
        }
        break;
    case 7:
        wr32(0x8c0a5b04u, r13);
        r4 = r13;
        break;
    case 8:
        if (r7 != 0u) {
            wr32(0x8c0a40a8u, r13);
            r4 = r13;
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        {
            u32 a = 0x8c0c7dc4u + ((r9 - 9u) << 1);
            wr16(a, (u16)(rd16(a) | 0x3000u));
        }
        r4 = r13;
        break;
    case 16:
        (void)call_fn(0x8c0225dau, sp, r4, r5, r6, r7, 0.0f);
        r4 = r13;
        break;
    default:
        break;
    }

    if (r4 == 0u) {
        return 1u;
    }
    wrf32(sp + 12u, 0.0f);
    r4 = call_fn(0x8c040ff2u, sp, 0x40000004u, r5, r6, r7, 0.0f);
    wr32(sp - 4u, r13);
    (void)call_fn(0x8c04ba3au, sp - 4u, r4, 0u, 0u, 0u, rdf32(sp + 12u));
    return 1u;
}
