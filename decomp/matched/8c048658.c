#include "tc_rt.h"

void fn_8c048658(void)
{
    TcArgs args = {0};
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r8;
    u32 r10;
    u32 r13;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* mov.l 0x8c048774,r3 ; fmov.s @r3,fr4 */
    r3 = 0x8c0a7310;
    fr4 = rdf32(r3);
    /* mov.l 0x8c048760,r13 */
    r13 = 0x8c0d64d4;
    /* fldi0 fr6 ; fldi0 fr5 */
    fr6 = 0.0f;
    fr5 = 0.0f;
    /* jsr @r2 -> 0x8c052568, delay slot: mov.l @r12,r4 */
    args.r[0] = rd32(0x8c0a5a64);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    tc_call(0x8c052568, &args);

    /* mov.l 0x8c04878c,r9 ; mov.l @r9,r3 */
    r3 = rd32(0x8c0a730c);
    /* mov.l 0x8c048788,r8 */
    r8 = 0xff11429e;
    /* cmp/pl r3 ; bf/s ... ; delay slot: mov #0,r10 */
    r10 = 0;
    if ((s32)r3 > 0) {
        do {
            /* LAB_8c048686 */
            r4 = rd32(0x8c0a5a64);
            /* tst r4,r4 ; bf/s ... ; delay slot: mov.l @(0x10,r13),r5 */
            r5 = rd32(r13 + 0x10);
            if (r4 == 0) {
                /* LAB_8c04868e */
                r4 = 0x8c0fc35c;
            }
            /* LAB_8c048690 */
            wr32(r4 + 0xc, r5);
            fr6 = rdf32(0x8c048798);
            fr5 = rdf32(r13 + 4);
            r4 = rd32(r13 + 8);
            /* jsr @r11 -> 0x8c052b24, delay slot: fmov.s @r13,fr4 */
            fr4 = rdf32(r13);
            args.r[0] = r4;
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            tc_call(0x8c052b24, &args);

            r4 = rd32(0x8c0a5a64);
            /* tst r4,r4 ; bf/s ... ; delay slot: mov r8,r5 */
            r5 = r8;
            if (r4 == 0) {
                /* LAB_8c0486a8 */
                r4 = 0x8c0fc35c;
            }
            /* LAB_8c0486aa */
            wr32(r4 + 0xc, r5);
            fr6 = rdf32(0x8c04879c);
            fr3 = rdf32(0x8c0487a0);
            fr5 = rdf32(r13 + 4);
            fr4 = rdf32(r13);
            fr2 = rdf32(0x8c0487a4);
            fr5 = fr5 + fr3;
            r4 = rd32(r13 + 8);
            /* jsr @r11 -> 0x8c052b24, delay slot: fadd fr2,fr4 */
            fr4 = fr4 + fr2;
            args.r[0] = r4;
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            tc_call(0x8c052b24, &args);

            /* mov.l @r9,r3 ; add #1,r10 ; cmp/ge r3,r10 ; bf/s ... ; delay slot: add #0x14,r13 */
            r3 = rd32(0x8c0a730c);
            r10 = r10 + 1;
            r13 = r13 + 0x14;
        } while ((s32)r10 < (s32)r3);
    }
    /* LAB_8c0486d0: epilogue */
}
