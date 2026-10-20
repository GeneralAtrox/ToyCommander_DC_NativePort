#include "tc_rt.h"

/* pref @a in the store-queue window (0xe0000000..0xe3ffffff) sends the 32-byte slot holding a.
 * Words of that slot the original never stored to (stores at base+0..base+16 are the ones this
 * function makes) still hold the block the queue sent 0x40 bytes earlier: copy them from slot-0x40. */
static void sq_send_fill(u32 a, u32 base)
{
    u32 slot;
    u32 i;
    u32 w;

    if ((a & 0xFC000000u) != 0xE0000000u) {
        return;
    }
    slot = a & ~31u;
    for (i = 0u; i < 8u; i++) {
        w = slot + 4u * i;
        if ((w - base) > 16u) {
            wr32(w, rd32(w - 0x40u));
        }
    }
}

void fn_8c0716b4(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const u32 sp = 0x8cffe000u;
    const u32 frame = sp - 16u;
    u32 r4 = param_1;
    u32 r5 = param_r5;
    u32 r6;
    u32 r7;
    u32 r13;
    u32 r14e;
    u32 i;
    TcArgs args;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    r14e = sh4_r(14);
    r13 = sh4_r(13);

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-8,r15 */
    wr32(sp - 4u, r13);
    wr32(sp - 8u, 0u);

    /* mov.l r7,@(4,r15) (stores the entry r7 = param_3), then mov r6,r7 */
    wr32(frame + 4u, param_3);
    r7 = param_2;
    r6 = param_2;

    fr3 = rdf32(r7);            /* fmov.s @r7,fr3 */
    fr4 = rdf32(r4);            /* fmov.s @r4,fr4 */
    fr4 = fr4 - fr3;            /* fsub fr3,fr4 */
    fr3 = 1e-6f;                /* fmov.s @r0,fr3 (literal 0x358637bd) */
    fr5 = rdf32(0x8c0fd600u);   /* fmov.s @r3,fr5 */
    fr6 = rdf32(0x8c0fd5fcu);   /* fmov.s @r2,fr6 */
    fr2 = fr4;                  /* fmov fr4,fr2 */
    if (fr2 < 0.0f) {
        fr2 = -fr2;             /* fabs fr2 */
    }
    if (fr2 > fr3) {
        fr2 = rdf32(r4);        /* fmov.s @r4,fr2 */
        fr1 = fr4;              /* fmov fr4,fr1 */
        fr2 = fr2 - fr6;        /* fsub fr6,fr2 */
        fr4 = fr2;              /* fmov fr2,fr4 */
        fr4 = fr4 / fr1;        /* fdiv fr1,fr4 (delay slot of bra) */
    } else {
        fr4 = 1.0f;             /* fldi1 fr4 */
    }

    /* common path: r6 = r14 */
    wrf32(r14e, fr6);                   /* fmov.s fr6,@r6 */
    wrf32(r14e + 12u, fr5);             /* fmov fr5,@(12,r6) */
    fr3 = rdf32(r7 + 4u);               /* fmov.s @(4,r7),fr3 */
    fr6 = rdf32(r7);                    /* fmov.s @r7,fr6 */
    fr7 = rdf32(r4 + 4u);               /* fmov.s @(4,r4),fr7 */
    fr3 = fr3 * fr6;                    /* fmul fr6,fr3 */
    fr0 = fr4;                          /* fmov fr4,fr0 */
    fr2 = rdf32(r4 + 8u);               /* fmov.s @(8,r4),fr2 */
    fr8 = fr3;                          /* fmov fr3,fr8 */
    fr8 = fr8 - fr7;                    /* fsub fr7,fr8 */
    fr3 = rdf32(r7 + 8u);               /* fmov.s @(8,r7),fr3 */
    fr3 = fr3 * fr6;                    /* fmul fr6,fr3 */
    fr7 = fr7 + fr0 * fr8;              /* fmac fr0,fr8,fr7 */
    fr6 = fr3;                          /* fmov fr3,fr6 */
    fr6 = fr6 - fr2;                    /* fsub fr2,fr6 */
    fr3 = fr7;                          /* fmov fr7,fr3 */
    fr3 = fr3 * fr5;                    /* fmul fr5,fr3 */
    wrf32(r14e + 4u, fr3);              /* fmov fr3,@(4,r6) */
    fr3 = rdf32(r4 + 8u);               /* fmov.s @(8,r4),fr3 */
    fr3 = fr3 + fr0 * fr6;              /* fmac fr0,fr6,fr3 */
    fr3 = fr3 * fr5;                    /* fmul fr5,fr3 */
    wrf32(r14e + 8u, fr3);              /* fmov fr3,@(8,r6) */
    wrf32(frame, fr4);                  /* fmov.s fr4,@r15 */
    r6 = rd32(frame + 4u);              /* mov.l @(4,r15),r6 */

    /* jsr @r3 : fn_8c074e08(r4 = r14, r5, r6, fr4) */
    args.r[0] = r14e;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(frame + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    (void)tc_call(0x8c074e08u, &args);

    /* after the call: r14 = r14 + 16 ... */
    wr32(r14e, 0xe0000000u);            /* mov.l r2,@r14 */
    fr3 = rdf32(0x8c0fc3b0u);           /* fmov.s @r3,fr3 */
    wrf32(r14e + 16u, fr3);             /* fmov.s fr3,@(16,r14) */
    sq_send_fill(r14e + 16u, r14e);     /* pref @r14 (r14 = r14e + 16) */
    sh4_set_r(14, r14e + 32u);
}
