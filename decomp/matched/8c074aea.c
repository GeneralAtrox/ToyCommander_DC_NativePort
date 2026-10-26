#include "tc_rt.h"

void fn_8c074aea(s32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c074aea  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c074aec  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c074aee  add #-20,r15 */
    r15 -= 20u;
    /* 8c074af0  mov #4,r0 */
    r0 = 0x4u;
    /* 8c074af2  mov r4,r13 */
    r13 = r4;
    /* 8c074af4  tst r13,r13 */
    t = r4 == 0;
    /* 8c074af6  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c074af8  fmov.s fr5,@r15 */
    wrf32(r15, fr5);
    /* 8c074afa  bt/s 0x8c074bb8; 8c074afc  mov.l r5,@(16,r15) */
    wr32(r15 + 16u, r5);
    if (!t) {
        /* 8c074afe  mov.l @(36,r13),r2 */
        /* 8c074b00  tst r2,r2 */
        /* 8c074b02  bf 0x8c074b0c */
        if (rd32(r13 + 36u) != 0) {
            /* 8c074b0c  mov r15,r5 */
            /* 8c074b0e  mov r15,r6 */
            /* 8c074b10  add #8,r5 */
            r5 = r15 + 8u;
            /* 8c074b12  add #12,r6 */
            r6 = r15 + 12u;
            /* 8c074b14  bsr 0x8c074bc0; 8c074b16  mov r13,r4 */
            r4 = r13;
            sh4_set_r(13, r13);
            a.r[0] = r13;
            a.r[1] = r5;
            a.r[2] = r6;
            r0 = tc_call(0x8c074bc0u, &a);
            r13 = sh4_r(13);
            /* 8c074b18  mova @(0x8c074c08),r0 */
            /* 8c074b1a  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c074c08u);
            /* 8c074b1c  mov.l @(16,r15),r0 */
            /* 8c074b1e  and #0x0d,r0 */
            r0 = rd32(r15 + 16u) & 0x0du;
            /* 8c074b20  cmp/eq #1,r0 */
            /* 8c074b22  bt 0x8c074b2c */
            if (r0 == 0x1u) {
                /* 8c074b2c  mov #8,r0 */
                /* 8c074b2e  fmov fr4,fr0 */
                fr0 = fr4;
                /* 8c074b30  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x8u);
                /* 8c074b32  mov #4,r0 */
                /* 8c074b34  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0x4u);
                /* 8c074b36  bra 0x8c074b44; 8c074b38  fmac fr0,fr3,fr2 */
                fr2 = sh4_fmac(fr0, fr3, fr2);
                /* 8c074b44  mov #4,r0 */
                r0 = 0x4u;
                /* 8c074b46  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
            } else {
                /* 8c074b24  cmp/eq #8,r0 */
                /* 8c074b26  bt 0x8c074b3a */
                if (r0 == 0x8u) {
                    /* 8c074b3a  mov #4,r0 */
                    /* 8c074b3c  fmov.s @(r0,r15),fr3 */
                    /* 8c074b3e  mov #8,r0 */
                    /* 8c074b40  fmov.s @(r0,r15),fr2 */
                    /* 8c074b42  fsub fr3,fr2 */
                    fr2 = rdf32(r15 + 0x8u) - rdf32(r15 + 0x4u);
                    /* 8c074b44  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c074b46  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                } else {
                    /* 8c074b28  bra 0x8c074b48; 8c074b2a  nop */
                }
            }
            /* 8c074b48  mov.l @(16,r15),r0 */
            /* 8c074b4a  and #0x32,r0 */
            r0 = rd32(r15 + 16u) & 0x32u;
            /* 8c074b4c  cmp/eq #2,r0 */
            /* 8c074b4e  bt 0x8c074b58 */
            if (r0 == 0x2u) {
                /* 8c074b58  mov #12,r0 */
                /* 8c074b5a  fmov.s @r15,fr2 */
                fr2 = rdf32(r15);
                /* 8c074b5c  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0xcu);
                /* 8c074b5e  fmov fr4,fr0 */
                fr0 = fr4;
                /* 8c074b60  bra 0x8c074b6c; 8c074b62  fmac fr0,fr3,fr2 */
                fr2 = sh4_fmac(fr0, fr3, fr2);
                /* 8c074b6c  fmov.s fr2,@r15 */
                wrf32(r15, fr2);
            } else {
                /* 8c074b50  cmp/eq #32,r0 */
                /* 8c074b52  bt 0x8c074b64 */
                if (r0 == 0x20u) {
                    /* 8c074b64  mov #12,r0 */
                    /* 8c074b66  fmov.s @r15,fr3 */
                    /* 8c074b68  fmov.s @(r0,r15),fr2 */
                    /* 8c074b6a  fsub fr3,fr2 */
                    fr2 = rdf32(r15 + 0xcu) - rdf32(r15);
                    /* 8c074b6c  fmov.s fr2,@r15 */
                    wrf32(r15, fr2);
                } else {
                    /* 8c074b54  bra 0x8c074b6e; 8c074b56  nop */
                }
            }
            /* 8c074b6e  mov #4,r0 */
            /* 8c074b70  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c074b72  fmov.s @(r0,r15),fr2 */
            /* 8c074b74  fcmp/gt fr2,fr3 */
            t = fr3 > rdf32(r15 + 0x4u);
            /* 8c074b76  bf/s 0x8c074b7e; 8c074b78  fldi1 fr5 */
            fr5 = 1.0f;
            if (t) {
                /* 8c074b7a  mov #4,r0 */
                r0 = 0x4u;
                /* 8c074b7c  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
            }
            /* 8c074b7e  mov #8,r0 */
            /* 8c074b80  fneg fr5 */
            fr5 = -fr5;
            /* 8c074b82  fmov.s @(r0,r15),fr4 */
            fr4 = rdf32(r15 + 0x8u);
            /* 8c074b84  mov #4,r0 */
            /* 8c074b86  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c074b88  fadd fr5,fr4 */
            fr4 = fr4 + fr5;
            /* 8c074b8a  fcmp/gt fr4,fr3 */
            t = fr3 > fr4;
            /* 8c074b8c  bf/s 0x8c074b94; 8c074b8e  fldi0 fr3 */
            fr3 = 0.0f;
            if (t) {
                /* 8c074b90  mov #4,r0 */
                r0 = 0x4u;
                /* 8c074b92  fmov.s fr4,@(r0,r15) */
                wrf32(r0 + r15, fr4);
            }
            /* 8c074b94  fmov.s @r15,fr2 */
            /* 8c074b96  fcmp/gt fr2,fr3 */
            /* 8c074b98  bf 0x8c074b9c */
            if (fr3 > rdf32(r15)) {
                /* 8c074b9a  fmov.s fr3,@r15 */
                wrf32(r15, fr3);
            }
            /* 8c074b9c  mov #12,r0 */
            /* 8c074b9e  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c074ba0  fmov.s @(r0,r15),fr4 */
            /* 8c074ba2  fadd fr5,fr4 */
            fr4 = rdf32(r15 + 0xcu) + fr5;
            /* 8c074ba4  fcmp/gt fr4,fr3 */
            /* 8c074ba6  bf 0x8c074baa */
            if (fr3 > fr4) {
                /* 8c074ba8  fmov.s fr4,@r15 */
                wrf32(r15, fr4);
            }
            /* 8c074baa  mov #4,r0 */
            /* 8c074bac  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c074bae  mov #24,r0 */
            r0 = 0x18u;
            /* 8c074bb0  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
            /* 8c074bb2  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
        } else {
            /* 8c074b04  mov #24,r0 */
            r0 = 0x18u;
            /* 8c074b06  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c074b08  bra 0x8c074bb4; 8c074b0a  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
        }
        /* 8c074bb4  mov #28,r0 */
        r0 = 0x1cu;
        /* 8c074bb6  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
    }
    /* 8c074bb8  add #20,r15 */
    r15 += 20u;
    /* 8c074bba  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c074bbc  rts; 8c074bbe  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
