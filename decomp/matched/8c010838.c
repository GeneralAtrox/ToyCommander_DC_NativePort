#include "tc_rt.h"

u32 fn_8c010838(void)
{
    TcArgs args = { 0 };
    u32 r0;
    u32 r3;
    u32 r4;
    u32 r6;
    u32 r7;
    u32 r12;
    u32 r13;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    s32 fpul;

    /* mov.l r13,@-r15 / mov.l r12,@-r15 / sts.l PR,@-r15 (entry values not visible to C) */
    wr32(0x8cffdffc, 0);
    wr32(0x8cffdff8, 0);
    wr32(0x8cffdff4, 0);

    r3 = 0x8c0d644c;
    r13 = rd32(r3);
    r13 = (r13 + 0x1fu) & 0xffffffe0u;

    /* lds r13,FPUL; float FPUL,fr3 (delay slot of bt/s, always runs) */
    fr3 = (f32)(s32)r13;
    if ((s32)r13 < 0) {
        /* FPUL = 0x4f800000 (2^32), fsts FPUL,fr2, fadd fr2,fr3 */
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }

    fr0 = rdf32(0x8c010920);
    fr2 = rdf32(0x8c0fce18);
    r4 = 0x8c0d6450;
    r3 = rd32(r4);
    fr3 = fr0 * fr2 + fr3; /* fmac fr0,fr2,fr3 */

    fpul = (s32)r3;
    fr2 = fr3;
    /* float FPUL,fr1 (delay slot of bt/s, always runs) */
    fr1 = (f32)(s32)r3;
    if ((s32)r3 < 0) {
        fr3 = rdf32(0x8c01091c);
        fr1 = fr1 + fr3;
    }

    if (fr1 > fr2) {
        /* call 1: jsr 0x8c056a0a, r4 = r13 */
        args.r[0] = r13;
        (void)tc_call(0x8c056a0a, &args);

        r7 = (u32)(s32)(s16)rd16(0x8c010916);
        r3 = 0;
        /* mov.l r3,@-r15: stack argument s0 of the next call */
        wr32(0x8cffdff0, r3);

        /* call 2: jsr 0x8c058cbe(r4 = 0x8c0c6ba4, r5 = 0, r6 = r7, r7, s0) */
        r6 = r7;
        args.r[0] = 0x8c0c6ba4;
        args.r[1] = r3;
        args.r[2] = r6;
        args.r[3] = r7;
        args.s[0] = r3;
        r0 = tc_call(0x8c058cbe, &args);

        if (r0 != 0) {
            r4 = 0x8c0c6ba4;
            fr4 = (r4 != 0) ? rdf32(r4 + 0x28) : 0.0f;

            fr3 = fr4;
            fpul = sh4_ftrc(fr3);
            r12 = 1;
            r4 = r12;
            wrf32(0x8c0c6be8, fr4);
            r6 = (u32)fpul;
            while ((s32)r4 < (s32)r6) {
                r4 = r4 << 1;
            }

            r6 = r4;
            fpul = (s32)r6;
            fr2 = rdf32(0x8c0c6be8);
            r4 = 0x8c0c6ba4;
            fr3 = (f32)(s32)fpul;
            fr2 = fr2 / fr3;
            wrf32(0x8c0c6be8, fr2);

            fr4 = (r4 != 0) ? rdf32(r4 + 0x2c) : 0.0f;

            fr3 = fr4;
            fpul = sh4_ftrc(fr3);
            r4 = r12;
            wrf32(0x8c0c6be4, fr4);
            r6 = (u32)fpul;
            while ((s32)r4 < (s32)r6) {
                r4 = r4 << 1;
            }

            r6 = r4;
            fpul = (s32)r6;
            fr2 = rdf32(0x8c0c6be4);
            r4 = 0x8c0c6ba4;
            fr3 = (f32)(s32)fpul;
            fr2 = fr2 / fr3;
            wrf32(0x8c0c6be4, fr2);

            /* call 3: jsr 0x8c058abc(r4 = 0x8c0c6ba4, r5 = r13) */
            args.r[0] = r4;
            args.r[1] = r13;
            r0 = tc_call(0x8c058abc, &args);

            if (r0 != 0) {
                wr32(0x8c0c6bec, r12);
                return 0x8c0c6ba4;
            }
        }
    }

    return 0;
}
