#include "tc_rt.h"

/* Builds the integer argument block for a tc_call: r4..r7 set, the rest zero. */
static TcArgs mk_args(u32 r4, u32 r5)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

s32 fn_8c09774c(s32 param_1, s32 param_2)
{
    u32 r14 = (u32)param_1;
    u32 sp = 0x8cffe000u - 12u;      /* local slot at @r15 after the prologue */
    u32 local;
    u32 r5;
    u32 target;
    u32 ret;
    u32 cnt;
    u8 flags;
    TcArgs a;

    /* prologue: mov.l r14,@-r15 ; sts.l PR,@-r15 (PR not modelled) ; add #-4,r15 ; mov.l r5,@r15 */
    wr32(0x8cffe000u - 4u, r14);
    local = (u32)param_2;
    wr32(sp, local);

    /* jsr 0x8c06ddc0 with r4 = @(0x10,r14), r5 = @(0x84,r14) */
    r5 = rd32(r14 + 0x84u);
    a = mk_args(rd32(r14 + 0x10u), r5);
    ret = tc_call(0x8c06ddc0u, &a);

    if ((s32)ret < 0) {
        /* LAB_8c097766 */
        return (s32)0xfffff83cu;
    }

    /* LAB_8c097770 */
    flags = rd8(r14 + 0xbbu);
    if ((flags & 0x8u) == 0u) {
        /* bt 0x8c09777c : bit clear, local stays as it is */
    } else {
        /* LAB_8c097778 */
        local = 1u;
        wr32(sp, 1u);
    }

    /* LAB_8c09777c */
    if (local != 0u) {
        /* LAB_8c097782: jsr @(0x28,r14) with r4 = r14 */
        target = rd32(r14 + 0x28u);
        a = mk_args(r14, r5);
        ret = tc_call(target, &a);
        if (ret != 0u) {
            /* LAB_8c09778e: return the callee's r0 */
            return (s32)ret;
        }

        /* LAB_8c09779a: jsr 0x8c06e032 with r5 = @(0xc,r14), r4 = @(0x10,r14) */
        r5 = rd32(r14 + 0xcu);
        a = mk_args(rd32(r14 + 0x10u), r5);
        ret = tc_call(0x8c06e032u, &a);
        wr32(sp, ret);
        local = ret;

        cnt = rd32(r14 + 0xacu);
        cnt = cnt + 1u;
        wr32(r14 + 0xacu, cnt);

        /* jsr @(0x2c,r14) with r4 = r14 */
        target = rd32(r14 + 0x2cu);
        a = mk_args(r14, r5);
        (void)tc_call(target, &a);

        if (local == 0xfffffffau) {
            /* LAB_8c0977b8 */
            return (s32)0xfffff839u;
        }
        /* LAB_8c0977d2 */
        return 0;
    }

    /* LAB_8c0977c2: jsr 0x8c06e032 with r4 = @(0x10,r14), r5 = 0 */
    r5 = 0u;
    a = mk_args(rd32(r14 + 0x10u), r5);
    (void)tc_call(0x8c06e032u, &a);
    cnt = rd32(r14 + 0x90u);
    cnt = cnt + 1u;
    wr32(r14 + 0x90u, cnt);

    /* LAB_8c0977d2 */
    return 0;
}
