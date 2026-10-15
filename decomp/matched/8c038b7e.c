#include "tc_rt.h"

u32 fn_8c038b7e(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdf84u;   /* r15 after the prologue: 0x8cffe000 - 0x1c - 0x60 */
    u32 p = param_1;        /* r8 */
    u32 r7 = p + 4u;
    u32 r5 = sp;
    u32 count = rd32(p);    /* r6 */
    u32 r10 = 4u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 k;
    f32 fr0;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;

    while (count > 0u) {
        fr9 = rdf32(r7);                    /* fmov.s @r4+,fr9 */
        fr6 = rdf32(0x8c0fd5bcu + 0x24u);   /* fmov.s @r12+,fr6 */
        fr8 = rdf32(r7 + 4u);               /* fmov.s @r4+,fr8 */
        fr7 = rdf32(0x8c0fd5bcu + 0x28u);   /* fmov.s @r12+,fr7 */
        fr9 = fr9 - fr6;                    /* fsub fr6,fr9 */
        fr5 = rdf32(r7 + 8u);               /* fmov.s @r4,fr5 */
        fr4 = rdf32(0x8c0fd5bcu + 0x2cu);   /* fmov.s @r12,fr4 */
        fr8 = fr8 - fr7;                    /* fsub fr7,fr8 */
        count = count - 1u;                 /* add #-0x1,r6 */
        fr5 = fr5 - fr4;                    /* fsub fr4,fr5 */
        wrf32(r5 + 8u, fr5);                /* fmov.s fr5,@r13 */
        wrf32(r5 + 4u, fr8);                /* fmov.s fr8,@-r13 */
        wrf32(r5, fr9);                     /* fmov.s fr9,@r11 */
        r7 = r7 + 12u;                      /* add #0xc,r7 */
        r5 = r5 + 12u;                      /* add #0xc,r5 */
    }

    r11 = 0x8c0fd62cu;
    for (;;) {
        r13 = rd32(p);
        r12 = sp;
        if (r13 == 0u) {
            return 0u;
        }
        for (;;) {
            args.r[0] = r11;
            args.r[1] = r12;
            args.r[2] = count;
            args.r[3] = r7;
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            args.fr[3] = fr7;
            args.fr[4] = fr8;
            args.fr[5] = fr9;
            for (k = 0u; k < 8u; k++) {
                args.s[k] = rd32(sp + 4u * k);
            }
            fr0 = tc_callf(0x8c0612ccu, &args);
            if (0.0f > fr0) {
                break;
            }
            r13 = r13 - 1u;
            if (r13 == 0u) {
                return 0u;
            }
            r12 = r12 + 12u;
        }
        r10 = r10 - 1u;
        if (r10 == 0u) {
            return 1u;
        }
        r11 = r11 + 12u;
    }
}
