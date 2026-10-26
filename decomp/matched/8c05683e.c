#include "tc_rt.h"

s32 fn_8c05683e(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c05683e  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c056840  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c056842  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c056844  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c056846  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c056848  add #-12,r15 */
    r15 -= 12u;
    /* 8c05684a  mov r4,r11 */
    r11 = r4;
    /* 8c05684c  tst r11,r11 */
    /* 8c05684e  bf 0x8c056854 */
    if (r4 == 0) {
        /* 8c056850  bra 0x8c05697c; 8c056852  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c056854  bsr 0x8c056a0a; 8c056856  mov r11,r4 */
        r4 = r11;
        sh4_set_r(11, r11);
        a.r[0] = r11;
        r0 = tc_call(0x8c056a0au, &a);
        r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c056858  mov.l @(0x8c056918),r3 */
        /* 8c05685a  mov.l @r3,r0 */
        r0 = rd32(0x8c0fce28u);
        /* 8c05685c  cmp/eq #0,r0 */
        /* 8c05685e  bt 0x8c05686c */
        if (r0 != 0x0u) {
            /* 8c056860  cmp/eq #4,r0 */
            /* 8c056862  bf 0x8c056868 */
            if (r0 == 0x4u) {
                /* 8c056864  bra 0x8c056978; 8c056866  nop */
            }
            /* 8c056868  bra 0x8c056978; 8c05686a  nop */
        } else {
            /* 8c05686c  mov.l @(0x8c05691c),r2 */
            /* 8c05686e  mov r11,r12 */
            /* 8c056870  mov.l @(0x8c056920),r1 */
            r1 = 0x000e0ffdu;
            /* 8c056872  mov r11,r13 */
            r13 = r11;
            /* 8c056874  mov.l @(0x8c056924),r10 */
            r10 = 0x0004b000u;
            /* 8c056876  add r2,r12 */
            r12 = r11 + 0x00095ffeu;
            /* 8c056878  bra 0x8c056974; 8c05687a  add r1,r13 */
            r13 += r1;
            for (;;) {
                /* 8c056974  cmp/pl r10 */
                /* 8c056976  bt 0x8c05687c */
                if ((s32)r10 <= 0) break;
                /* 8c05687c  mov r12,r7 */
                /* 8c05687e  mov.w @r7,r5 */
                r5 = (u32)(s32)(s16)rd16(r12);
                /* 8c056880  mov #31,r4 */
                /* 8c056882  mov r13,r6 */
                r6 = r13;
                /* 8c056884  extu.w r5,r5 */
                r5 = r5 & 0xffffu;
                /* 8c056886  mov r5,r3 */
                /* 8c056888  and r4,r3 */
                /* 8c05688a  lds r3,fpul */
                fpul = (r5 & 0x1fu);
                /* 8c05688c  mova @(0x8c056928),r0 */
                /* 8c05688e  mov r5,r3 */
                /* 8c056890  mov #-5,r2 */
                /* 8c056892  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c056928u);
                /* 8c056894  mov #63,r7 */
                /* 8c056896  float fpul,fr3 */
                fr3 = (f32)(s32)fpul;
                /* 8c056898  shad r2,r3 */
                r3 = (0x80000000u) == 0 ? r5 << (0x1bu) : (0x1bu) == 0 ? (u32)((s32)r5 >> 31) : (u32)((s32)r5 >> (32u - (0x1bu)));
                /* 8c05689a  mova @(0x8c05692c),r0 */
                /* 8c05689c  fmov fr5,fr0 */
                fr0 = fr5;
                /* 8c05689e  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c05692cu);
                /* 8c0568a0  and r7,r3 */
                r3 &= 0x3fu;
                /* 8c0568a2  lds r3,fpul */
                fpul = r3;
                /* 8c0568a4  mova @(0x8c056930),r0 */
                /* 8c0568a6  fmov fr4,fr2 */
                /* 8c0568a8  mov #-11,r3 */
                /* 8c0568aa  fmac fr0,fr3,fr2 */
                fr2 = sh4_fmac(fr0, fr3, fr4);
                /* 8c0568ac  fmov fr4,fr1 */
                fr1 = fr4;
                /* 8c0568ae  float fpul,fr3 */
                fr3 = (f32)(s32)fpul;
                /* 8c0568b0  fmov.s fr2,@r15 */
                wrf32(r15, fr2);
                /* 8c0568b2  fmov.s @r0,fr6 */
                fr6 = rdf32(0x8c056930u);
                /* 8c0568b4  mov #4,r0 */
                r0 = 0x4u;
                /* 8c0568b6  fmov fr6,fr0 */
                /* 8c0568b8  fmac fr0,fr3,fr1 */
                fr1 = sh4_fmac(fr6, fr3, fr1);
                /* 8c0568ba  fmov.s fr1,@(r0,r15) */
                wrf32(r0 + r15, fr1);
                /* 8c0568bc  shad r3,r5 */
                r5 = (0x80000000u) == 0 ? r5 << (0x15u) : (0x15u) == 0 ? (u32)((s32)r5 >> 31) : (u32)((s32)r5 >> (32u - (0x15u)));
                /* 8c0568be  fmov fr5,fr0 */
                fr0 = fr5;
                /* 8c0568c0  and r4,r5 */
                r5 &= 0x1fu;
                /* 8c0568c2  lds r5,fpul */
                fpul = r5;
                /* 8c0568c4  mov #8,r0 */
                r0 = 0x8u;
                /* 8c0568c6  mov.w @(0x8c05690e),r5 */
                r5 = 0xffu;
                /* 8c0568c8  float fpul,fr3 */
                /* 8c0568ca  fmac fr0,fr3,fr4 */
                fr4 = sh4_fmac(fr0, ((f32)(s32)fpul), fr4);
                /* 8c0568cc  fmov fr2,fr3 */
                fr3 = fr2;
                /* 8c0568ce  fmov.s fr4,@(r0,r15) */
                wrf32(r0 + r15, fr4);
                /* 8c0568d0  mova @(0x8c056934),r0 */
                /* 8c0568d2  fmov.s fr2,@r15 */
                wrf32(r15, fr2);
                /* 8c0568d4  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c056934u);
                /* 8c0568d6  fcmp/gt fr4,fr3 */
                t = fr3 > fr4;
                /* 8c0568d8  bf/s 0x8c0568e0; 8c0568da  mov #0,r4 */
                r4 = 0x0u;
                if (t) {
                    /* 8c0568dc  bra 0x8c0568f2; 8c0568de  mov r5,r7 */
                    r7 = r5;
                } else {
                    /* 8c0568e0  fmov.s @r15,fr2 */
                    /* 8c0568e2  fldi0 fr3 */
                    /* 8c0568e4  fcmp/gt fr2,fr3 */
                    /* 8c0568e6  bf 0x8c0568ec */
                    if ((0.0f) > rdf32(r15)) {
                        /* 8c0568e8  bra 0x8c0568f2; 8c0568ea  mov r4,r7 */
                        r7 = r4;
                    } else {
                        /* 8c0568ec  fmov.s @r15,fr3 */
                        /* 8c0568ee  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(rdf32(r15));
                        /* 8c0568f0  sts fpul,r7 */
                        r7 = fpul;
                    }
                }
                /* 8c0568f2  mov #4,r0 */
                /* 8c0568f4  mov.b r7,@r6 */
                wr8(r6, (u8)r7);
                /* 8c0568f6  fmov.s @(r0,r15),fr3 */
                /* 8c0568f8  fcmp/gt fr4,fr3 */
                /* 8c0568fa  bf 0x8c056900 */
                if (rdf32(r15 + 0x4u) > fr4) {
                    /* 8c0568fc  bra 0x8c056940; 8c0568fe  mov r5,r7 */
                    r7 = r5;
                } else {
                    /* 8c056900  mov #4,r0 */
                    /* 8c056902  fldi0 fr3 */
                    /* 8c056904  fmov.s @(r0,r15),fr2 */
                    /* 8c056906  fcmp/gt fr2,fr3 */
                    /* 8c056908  bf 0x8c056938 */
                    if ((0.0f) > rdf32(r15 + 0x4u)) {
                        /* 8c05690a  bra 0x8c056940; 8c05690c  mov r4,r7 */
                        r7 = r4;
                    } else {
                        /* 8c056938  mov #4,r0 */
                        /* 8c05693a  fmov.s @(r0,r15),fr3 */
                        /* 8c05693c  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(rdf32(r15 + 0x4u));
                        /* 8c05693e  sts fpul,r7 */
                        r7 = fpul;
                    }
                }
                /* 8c056940  mov r7,r0 */
                /* 8c056942  nop */
                /* 8c056944  mov.b r0,@(1,r6) */
                wr8(r6 + 1u, (u8)r7);
                /* 8c056946  mov #8,r0 */
                /* 8c056948  fmov.s @(r0,r15),fr3 */
                /* 8c05694a  fcmp/gt fr4,fr3 */
                /* 8c05694c  bf 0x8c056952 */
                if (rdf32(r15 + 0x8u) > fr4) {
                    /* 8c05694e  bra 0x8c056968; 8c056950  mov r5,r7 */
                    r7 = r5;
                } else {
                    /* 8c056952  mov #8,r0 */
                    /* 8c056954  fldi0 fr3 */
                    /* 8c056956  fmov.s @(r0,r15),fr2 */
                    /* 8c056958  fcmp/gt fr2,fr3 */
                    /* 8c05695a  bf 0x8c056960 */
                    if ((0.0f) > rdf32(r15 + 0x8u)) {
                        /* 8c05695c  bra 0x8c056968; 8c05695e  mov r4,r7 */
                        r7 = r4;
                    } else {
                        /* 8c056960  mov #8,r0 */
                        /* 8c056962  fmov.s @(r0,r15),fr3 */
                        /* 8c056964  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(rdf32(r15 + 0x8u));
                        /* 8c056966  sts fpul,r7 */
                        r7 = fpul;
                    }
                }
                /* 8c056968  mov r7,r0 */
                /* 8c05696a  nop */
                /* 8c05696c  add #-2,r12 */
                r12 -= 2u;
                /* 8c05696e  mov.b r0,@(2,r6) */
                wr8(r6 + 2u, (u8)r7);
                /* 8c056970  add #-3,r13 */
                r13 -= 3u;
                /* 8c056972  add #-1,r10 */
                r10 -= 1u;
            }
        }
        /* 8c056978  mov r11,r0 */
        r0 = r11;
        /* 8c05697a  nop */
    }
    /* 8c05697c  add #12,r15 */
    r15 += 12u;
    /* 8c05697e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c056980  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c056982  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c056984  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c056986  rts; 8c056988  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
