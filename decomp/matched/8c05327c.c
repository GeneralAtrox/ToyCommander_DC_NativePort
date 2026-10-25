#include "tc_rt.h"

s32 fn_8c05327c(u32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    r4 = (u32)param_1;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c05327c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c05327e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c053280  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c053282  add #-4,r15 */
    r15 -= 4u;
    /* 8c053284  mov.l @(0x8c0534ec),r2 */
    /* 8c053286  mov #0,r3 */
    /* 8c053288  mov.l @(0x8c0534f4),r11 */
    r11 = 0x8c0fc3a8u;
    /* 8c05328a  mov.l r3,@r2 */
    wr32(0x8c0fc3c0u, 0x0u);
    /* 8c05328c  mov.w @(8,r4),r0 */
    r0 = (u32)(s32)(s16)rd16(r4 + 8u);
    /* 8c05328e  mov.l @(0x8c0534f0),r3 */
    /* 8c053290  mov r0,r1 */
    /* 8c053292  mov.l @(0x8c0534f8),r12 */
    r12 = 0x8c0fc398u;
    /* 8c053294  mov.w r1,@r3 */
    wr16(0x8c0fc3a0u, (u16)r0);
    /* 8c053296  mov.l @r11,r1 */
    /* 8c053298  tst r1,r1 */
    t = rd32(0x8c0fc3a8u) == 0;
    /* 8c05329a  bt/s 0x8c0532b0; 8c05329c  mov.l @(4,r4),r13 */
    r13 = rd32(r4 + 4u);
    /* 8c05329e  mov.l @(0x8c0534fc),r1 */
    /* 8c0532a0  fldi0 fr3 */
    /* 8c0532a2  fmov.s @r1,fr2 */
    /* 8c0532a4  fcmp/gt fr3,fr2 */
    /* 8c0532a6  bf 0x8c0532b0 */
    if (t || !(rdf32(0x8c0fc3acu) > (0.0f))) {
        /* 8c0532b0  mov.l @r4,r3 */
        r3 = rd32(r4);
        /* 8c0532b2  bra 0x8c053482; 8c0532b4  mov.l r3,@r12 */
        wr32(r12, r3);
    } else {
        /* 8c0532a8  mov.l @r11,r0 */
        /* 8c0532aa  mov.l @r0,r2 */
        r2 = rd32(rd32(r11));
        /* 8c0532ac  tst r2,r2 */
        /* 8c0532ae  bf 0x8c0532b6 */
        if (r2 != 0) {
            /* 8c0532b6  mov.l @(0x8c0534fc),r2 */
            /* 8c0532b8  fmov.s @r2,fr3 */
            fr3 = rdf32(0x8c0fc3acu);
            /* 8c0532ba  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
            /* 8c0532bc  fmov.s @r15,fr2 */
            fr2 = rdf32(r15);
            /* 8c0532be  fldi1 fr3 */
            fr3 = 1.0f;
            /* 8c0532c0  fcmp/gt fr3,fr2 */
            /* 8c0532c2  bf 0x8c0532c6 */
            if (fr2 > fr3) {
                /* 8c0532c4  fmov.s fr3,@r15 */
                wrf32(r15, fr3);
            }
            /* 8c0532c6  mov.l @r4,r3 */
            r3 = rd32(r4);
            /* 8c0532c8  mov.l @(0x8c053500),r7 */
            r7 = 0x8c0fc3fcu;
            /* 8c0532ca  mov.l @r3,r2 */
            r2 = rd32(r3);
            /* 8c0532cc  mov.l @(4,r3),r1 */
            r1 = rd32(r3 + 4u);
            /* 8c0532ce  mov.l r2,@r7 */
            wr32(0x8c0fc3fcu, r2);
            /* 8c0532d0  mov.l r1,@(4,r7) */
            wr32(0x8c0fc400u, r1);
            /* 8c0532d2  mov.l @(8,r3),r2 */
            r2 = rd32(r3 + 8u);
            /* 8c0532d4  mov.l @(12,r3),r1 */
            r1 = rd32(r3 + 12u);
            /* 8c0532d6  mov.l r2,@(8,r7) */
            wr32(0x8c0fc404u, r2);
            /* 8c0532d8  mov.l r1,@(12,r7) */
            wr32(0x8c0fc408u, r1);
            /* 8c0532da  mov.l @(16,r3),r2 */
            r2 = rd32(r3 + 16u);
            /* 8c0532dc  mov.l @(20,r3),r1 */
            r1 = rd32(r3 + 20u);
            /* 8c0532de  mov.l r2,@(16,r7) */
            wr32(0x8c0fc40cu, r2);
            /* 8c0532e0  mov.l r1,@(20,r7) */
            wr32(0x8c0fc410u, r1);
            /* 8c0532e2  mov.l @(24,r3),r2 */
            r2 = rd32(r3 + 24u);
            /* 8c0532e4  mov.l @(28,r3),r1 */
            r1 = rd32(r3 + 28u);
            /* 8c0532e6  mov.l r2,@(24,r7) */
            wr32(0x8c0fc414u, r2);
            /* 8c0532e8  mov.l r1,@(28,r7) */
            wr32(0x8c0fc418u, r1);
            /* 8c0532ea  mov.l @(32,r3),r2 */
            r2 = rd32(r3 + 32u);
            /* 8c0532ec  mov.l @(36,r3),r1 */
            r1 = rd32(r3 + 36u);
            /* 8c0532ee  mov.l r2,@(32,r7) */
            wr32(0x8c0fc41cu, r2);
            /* 8c0532f0  mov.l r1,@(36,r7) */
            wr32(0x8c0fc420u, r1);
            /* 8c0532f2  mov.l @(40,r3),r2 */
            r2 = rd32(r3 + 40u);
            /* 8c0532f4  mov.l @(44,r3),r1 */
            r1 = rd32(r3 + 44u);
            /* 8c0532f6  mov.l r2,@(40,r7) */
            wr32(0x8c0fc424u, r2);
            /* 8c0532f8  mov.l r1,@(44,r7) */
            wr32(0x8c0fc428u, r1);
            /* 8c0532fa  mov.l @(48,r3),r2 */
            /* 8c0532fc  mov.l r2,@(48,r7) */
            wr32(0x8c0fc42cu, rd32(r3 + 48u));
            /* 8c0532fe  mov r7,r0 */
            /* 8c053300  nop */
            /* 8c053302  mov.l r7,@r12 */
            wr32(r12, 0x8c0fc3fcu);
            /* 8c053304  mov.l @r11,r4 */
            r4 = rd32(r11);
            /* 8c053306  mov r4,r0 */
            /* 8c053308  nop */
            /* 8c05330a  mov.b @r0,r0 */
            /* 8c05330c  tst #0x01,r0 */
            t = ((u32)(s32)(s8)rd8(r4) & 0x01u) == 0;
            /* 8c05330e  bt/s 0x8c053356; 8c053310  mov r4,r2 */
            r2 = r4;
            if (!t) {
                /* 8c053312  tst r13,r13 */
                /* 8c053314  bt 0x8c05332c */
                /* 8c053316  mov.l @(0x8c053500),r0 */
                /* 8c053318  mov.b @r0,r0 */
                /* 8c05331a  tst #0x10,r0 */
                /* 8c05331c  bf 0x8c05332c */
                if (r13 == 0 || ((u32)(s32)(s8)rd8(0x8c0fc3fcu) & 0x10u) != 0) {
                    /* 8c05332c  mov r7,r6 */
                    /* 8c05332e  add #4,r6 */
                    r6 = r7 + 4u;
                    /* 8c053330  mov r6,r5 */
                    /* 8c053332  add #4,r4 */
                    r4 += 4u;
                    /* 8c053334  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c053336  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r6);
                    r5 = r6 + 4u;
                    /* 8c053338  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r4);
                    r4 += 4u;
                    /* 8c05333a  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r5);
                    r5 += 4u;
                    /* 8c05333c  fsub fr7,fr8 */
                    fr8 = fr8 - fr7;
                    /* 8c05333e  fmov.s @r4,fr4 */
                    fr4 = rdf32(r4);
                    /* 8c053340  fmov.s @r5,fr5 */
                    fr5 = rdf32(r5);
                    /* 8c053342  fsub fr6,fr9 */
                    fr9 = fr9 - fr6;
                    /* 8c053344  fmov.s @r15,fr10 */
                    fr10 = rdf32(r15);
                    /* 8c053346  fsub fr5,fr4 */
                    fr4 = fr4 - fr5;
                    /* 8c053348  fmov fr10,fr0 */
                    fr0 = fr10;
                    /* 8c05334a  fmac fr0,fr8,fr7 */
                    fr7 = sh4_fmac(fr0, fr8, fr7);
                    /* 8c05334c  fmac fr0,fr9,fr6 */
                    fr6 = sh4_fmac(fr0, fr9, fr6);
                    /* 8c05334e  fmac fr0,fr4,fr5 */
                    fr5 = sh4_fmac(fr0, fr4, fr5);
                    /* 8c053350  fmov.s fr5,@r5 */
                    wrf32(r5, fr5);
                    /* 8c053352  fmov.s fr6,@-r5 */
                    r5 -= 4u;
                    wrf32(r5, fr6);
                    /* 8c053354  fmov.s fr7,@r6 */
                    wrf32(r6, fr7);
                } else {
                    /* 8c05331e  mov.l @(4,r4),r1 */
                    r1 = rd32(r4 + 4u);
                    /* 8c053320  mov.l @(8,r4),r2 */
                    r2 = rd32(r4 + 8u);
                    /* 8c053322  mov.l r1,@(4,r7) */
                    wr32(r7 + 4u, r1);
                    /* 8c053324  mov.l r2,@(8,r7) */
                    wr32(r7 + 8u, r2);
                    /* 8c053326  mov.l @(12,r4),r1 */
                    r1 = rd32(r4 + 12u);
                    /* 8c053328  bra 0x8c053356; 8c05332a  mov.l r1,@(12,r7) */
                    wr32(r7 + 12u, r1);
                }
            }
            /* 8c053356  mov.l @r11,r4 */
            r4 = rd32(r11);
            /* 8c053358  mov r4,r0 */
            /* 8c05335a  nop */
            /* 8c05335c  mov.b @r0,r0 */
            /* 8c05335e  tst #0x02,r0 */
            /* 8c053360  bt 0x8c0533a6 */
            if (((u32)(s32)(s8)rd8(r4) & 0x02u) != 0) {
                /* 8c053362  tst r13,r13 */
                /* 8c053364  bt 0x8c05337c */
                /* 8c053366  mov.l @(0x8c053500),r0 */
                /* 8c053368  mov.b @r0,r0 */
                /* 8c05336a  tst #0x10,r0 */
                /* 8c05336c  bf 0x8c05337c */
                if (r13 == 0 || ((u32)(s32)(s8)rd8(0x8c0fc3fcu) & 0x10u) != 0) {
                    /* 8c05337c  mov r7,r6 */
                    /* 8c05337e  add #16,r6 */
                    r6 = r7 + 16u;
                    /* 8c053380  mov r6,r5 */
                    /* 8c053382  add #16,r4 */
                    r4 += 16u;
                    /* 8c053384  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r4);
                    r4 += 4u;
                    /* 8c053386  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r6);
                    r5 = r6 + 4u;
                    /* 8c053388  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c05338a  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r5);
                    r5 += 4u;
                    /* 8c05338c  fsub fr6,fr9 */
                    fr9 = fr9 - fr6;
                    /* 8c05338e  fmov.s @r4,fr4 */
                    fr4 = rdf32(r4);
                    /* 8c053390  fmov.s @r5,fr5 */
                    fr5 = rdf32(r5);
                    /* 8c053392  fsub fr7,fr8 */
                    fr8 = fr8 - fr7;
                    /* 8c053394  fmov.s @r15,fr10 */
                    fr10 = rdf32(r15);
                    /* 8c053396  fsub fr5,fr4 */
                    fr4 = fr4 - fr5;
                    /* 8c053398  fmov fr10,fr0 */
                    fr0 = fr10;
                    /* 8c05339a  fmac fr0,fr9,fr6 */
                    fr6 = sh4_fmac(fr0, fr9, fr6);
                    /* 8c05339c  fmac fr0,fr8,fr7 */
                    fr7 = sh4_fmac(fr0, fr8, fr7);
                    /* 8c05339e  fmac fr0,fr4,fr5 */
                    fr5 = sh4_fmac(fr0, fr4, fr5);
                    /* 8c0533a0  fmov.s fr5,@r5 */
                    wrf32(r5, fr5);
                    /* 8c0533a2  fmov.s fr7,@-r5 */
                    r5 -= 4u;
                    wrf32(r5, fr7);
                    /* 8c0533a4  fmov.s fr6,@r6 */
                    wrf32(r6, fr6);
                } else {
                    /* 8c05336e  mov.l @(16,r4),r1 */
                    r1 = rd32(r4 + 16u);
                    /* 8c053370  mov.l @(20,r4),r2 */
                    r2 = rd32(r4 + 20u);
                    /* 8c053372  mov.l r1,@(16,r7) */
                    wr32(r7 + 16u, r1);
                    /* 8c053374  mov.l r2,@(20,r7) */
                    wr32(r7 + 20u, r2);
                    /* 8c053376  mov.l @(24,r4),r1 */
                    r1 = rd32(r4 + 24u);
                    /* 8c053378  bra 0x8c0533a6; 8c05337a  mov.l r1,@(24,r7) */
                    wr32(r7 + 24u, r1);
                }
            }
            /* 8c0533a6  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c0533a8  mov.l @r11,r4 */
            r4 = rd32(r11);
            /* 8c0533aa  fldi1 fr11 */
            fr11 = 1.0f;
            /* 8c0533ac  mov r4,r0 */
            /* 8c0533ae  nop */
            /* 8c0533b0  mov.b @r0,r0 */
            /* 8c0533b2  tst #0x04,r0 */
            t = ((u32)(s32)(s8)rd8(r4) & 0x04u) == 0;
            /* 8c0533b4  bt/s 0x8c053424; 8c0533b6  fsub fr3,fr11 */
            fr11 = fr11 - fr3;
            if (!t) {
                /* 8c0533b8  mov r7,r0 */
                /* 8c0533ba  nop */
                /* 8c0533bc  mov.b @r0,r0 */
                /* 8c0533be  tst #0x04,r0 */
                /* 8c0533c0  bf 0x8c0533e8 */
                if (((u32)(s32)(s8)rd8(r7) & 0x04u) != 0) {
                    /* 8c0533e8  mov r7,r6 */
                    /* 8c0533ea  add #28,r6 */
                    r6 = r7 + 28u;
                    /* 8c0533ec  mov r6,r5 */
                    /* 8c0533ee  add #28,r4 */
                    r4 += 28u;
                    /* 8c0533f0  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c0533f2  mov #40,r0 */
                    r0 = 0x28u;
                    /* 8c0533f4  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r6);
                    r5 = r6 + 4u;
                    /* 8c0533f6  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r4);
                    r4 += 4u;
                    /* 8c0533f8  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r5);
                    r5 += 4u;
                    /* 8c0533fa  fsub fr6,fr8 */
                    fr8 = fr8 - fr6;
                    /* 8c0533fc  fmov.s @r4,fr4 */
                    fr4 = rdf32(r4);
                    /* 8c0533fe  fmov.s @r5,fr5 */
                    fr5 = rdf32(r5);
                    /* 8c053400  fsub fr7,fr9 */
                    fr9 = fr9 - fr7;
                    /* 8c053402  fmov.s @r15,fr10 */
                    fr10 = rdf32(r15);
                    /* 8c053404  fsub fr5,fr4 */
                    fr4 = fr4 - fr5;
                    /* 8c053406  fmov fr10,fr0 */
                    fr0 = fr10;
                    /* 8c053408  fmac fr0,fr8,fr6 */
                    fr6 = sh4_fmac(fr0, fr8, fr6);
                    /* 8c05340a  fmac fr0,fr9,fr7 */
                    fr7 = sh4_fmac(fr0, fr9, fr7);
                    /* 8c05340c  fmac fr0,fr4,fr5 */
                    fr5 = sh4_fmac(fr0, fr4, fr5);
                    /* 8c05340e  fmov.s fr5,@r5 */
                    wrf32(r5, fr5);
                    /* 8c053410  fmov.s fr7,@-r5 */
                    r5 -= 4u;
                    wrf32(r5, fr7);
                    /* 8c053412  fmov.s fr6,@r6 */
                    wrf32(r6, fr6);
                    /* 8c053414  mov.l @r11,r2 */
                    /* 8c053416  fmov.s @r15,fr0 */
                    /* 8c053418  fmov.s @(r0,r2),fr3 */
                    /* 8c05341a  fmov.s @(r0,r7),fr2 */
                    /* 8c05341c  fmul fr0,fr3 */
                    /* 8c05341e  fmov fr11,fr0 */
                    /* 8c053420  fmac fr0,fr2,fr3 */
                    fr3 = sh4_fmac(fr11, rdf32(r7 + 0x28u), (rdf32(rd32(r11) + 0x28u) * rdf32(r15)));
                } else {
                    /* 8c0533c2  add #28,r4 */
                    r4 += 28u;
                    /* 8c0533c4  fmov.s @r15,fr7 */
                    fr7 = rdf32(r15);
                    /* 8c0533c6  fmov.s @r4+,fr5 */
                    fr5 = rdf32(r4);
                    r4 += 4u;
                    /* 8c0533c8  mov r7,r6 */
                    /* 8c0533ca  add #28,r6 */
                    r6 = r7 + 28u;
                    /* 8c0533cc  fmov.s @r4+,fr6 */
                    fr6 = rdf32(r4);
                    r4 += 4u;
                    /* 8c0533ce  fmul fr7,fr5 */
                    fr5 = fr5 * fr7;
                    /* 8c0533d0  mov r6,r5 */
                    /* 8c0533d2  add #8,r5 */
                    r5 = r6 + 8u;
                    /* 8c0533d4  fmov.s @r4,fr4 */
                    fr4 = rdf32(r4);
                    /* 8c0533d6  fmul fr7,fr6 */
                    fr6 = fr6 * fr7;
                    /* 8c0533d8  mov #40,r0 */
                    r0 = 0x28u;
                    /* 8c0533da  fmul fr7,fr4 */
                    fr4 = fr4 * fr7;
                    /* 8c0533dc  fmov.s fr4,@r5 */
                    wrf32(r5, fr4);
                    /* 8c0533de  fmov.s fr6,@-r5 */
                    r5 -= 4u;
                    wrf32(r5, fr6);
                    /* 8c0533e0  fmov.s fr5,@r6 */
                    wrf32(r6, fr5);
                    /* 8c0533e2  mov.l @r11,r2 */
                    r2 = rd32(r11);
                    /* 8c0533e4  bra 0x8c053422; 8c0533e6  fmov.s @(r0,r2),fr3 */
                    fr3 = rdf32(r0 + r2);
                }
                /* 8c053422  fmov.s fr3,@(r0,r7) */
                wrf32(r0 + r7, fr3);
            }
            /* 8c053424  mov.l @r11,r0 */
            /* 8c053426  mov.b @r0,r0 */
            r0 = (u32)(s32)(s8)rd8(rd32(r11));
            /* 8c053428  tst #0x08,r0 */
            /* 8c05342a  bt 0x8c05344e */
            if ((r0 & 0x08u) != 0) {
                /* 8c05342c  mov r7,r0 */
                /* 8c05342e  nop */
                /* 8c053430  mov.b @r0,r0 */
                /* 8c053432  tst #0x08,r0 */
                /* 8c053434  bf 0x8c05343c */
                if (((u32)(s32)(s8)rd8(r7) & 0x08u) == 0) {
                    /* 8c053436  mov #44,r0 */
                    r0 = 0x2cu;
                    /* 8c053438  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c05343a  fmov.s fr3,@(r0,r7) */
                    wrf32(r0 + r7, fr3);
                }
                /* 8c05343c  mov.l @r11,r3 */
                r3 = rd32(r11);
                /* 8c05343e  mov #44,r0 */
                r0 = 0x2cu;
                /* 8c053440  fmov.s @r15,fr0 */
                /* 8c053442  fmov.s @(r0,r3),fr3 */
                /* 8c053444  fmov.s @(r0,r7),fr2 */
                /* 8c053446  fmul fr0,fr3 */
                /* 8c053448  fmov fr11,fr0 */
                /* 8c05344a  fmac fr0,fr2,fr3 */
                fr3 = sh4_fmac(fr11, rdf32(r7 + 0x2cu), (rdf32(r3 + 0x2cu) * rdf32(r15)));
                /* 8c05344c  fmov.s fr3,@(r0,r7) */
                wrf32(r0 + r7, fr3);
            }
            /* 8c05344e  mov.l @r11,r0 */
            /* 8c053450  mov.b @r0,r0 */
            r0 = (u32)(s32)(s8)rd8(rd32(r11));
            /* 8c053452  tst #0x10,r0 */
            /* 8c053454  bt 0x8c053478 */
            if ((r0 & 0x10u) != 0) {
                /* 8c053456  mov r7,r0 */
                /* 8c053458  nop */
                /* 8c05345a  mov.b @r0,r0 */
                /* 8c05345c  tst #0x10,r0 */
                /* 8c05345e  bf 0x8c053466 */
                if (((u32)(s32)(s8)rd8(r7) & 0x10u) == 0) {
                    /* 8c053460  mov #48,r0 */
                    r0 = 0x30u;
                    /* 8c053462  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c053464  fmov.s fr3,@(r0,r7) */
                    wrf32(r0 + r7, fr3);
                }
                /* 8c053466  mov.l @r11,r3 */
                r3 = rd32(r11);
                /* 8c053468  mov #48,r0 */
                r0 = 0x30u;
                /* 8c05346a  fmov.s @r15,fr0 */
                /* 8c05346c  fmov.s @(r0,r3),fr3 */
                /* 8c05346e  fmov.s @(r0,r7),fr2 */
                /* 8c053470  fmul fr0,fr3 */
                /* 8c053472  fmov fr11,fr0 */
                /* 8c053474  fmac fr0,fr2,fr3 */
                fr3 = sh4_fmac(fr11, rdf32(r7 + 0x30u), (rdf32(r3 + 0x30u) * rdf32(r15)));
                /* 8c053476  fmov.s fr3,@(r0,r7) */
                wrf32(r0 + r7, fr3);
            }
            /* 8c053478  mov.l @r11,r3 */
            r3 = rd32(r11);
            /* 8c05347a  mov.l @r7,r2 */
            r2 = rd32(r7);
            /* 8c05347c  mov.l @r3,r3 */
            r3 = rd32(r3);
            /* 8c05347e  or r3,r2 */
            r2 |= r3;
            /* 8c053480  mov.l r2,@r7 */
            wr32(r7, r2);
        } else {
            /* 8c0532b0  mov.l @r4,r3 */
            r3 = rd32(r4);
            /* 8c0532b2  bra 0x8c053482; 8c0532b4  mov.l r3,@r12 */
            wr32(r12, r3);
        }
    }
    /* 8c053482  mov.l @(0x8c053508),r6 */
    r6 = 0x8c0fc3b4u;
    /* 8c053484  mov #0,r2 */
    /* 8c053486  mov.l @(0x8c05350c),r3 */
    /* 8c053488  mov.l @(0x8c053510),r7 */
    r7 = 0x8c0fc3b8u;
    /* 8c05348a  mov.l @(0x8c053504),r5 */
    r5 = 0x8c0fc3b0u;
    /* 8c05348c  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c05348e  fmov.s fr3,@r5 */
    wrf32(r5, fr3);
    /* 8c053490  mov.l r3,@r6 */
    wr32(0x8c0fc3b4u, 0xff000000u);
    /* 8c053492  mov.l r2,@r7 */
    wr32(0x8c0fc3b8u, 0x0u);
    /* 8c053494  mov.l @r12,r4 */
    r4 = rd32(r12);
    /* 8c053496  mov r4,r0 */
    /* 8c053498  nop */
    /* 8c05349a  mov.b @r0,r0 */
    /* 8c05349c  tst #0x08,r0 */
    /* 8c05349e  bt 0x8c0534d2 */
    if (((u32)(s32)(s8)rd8(r4) & 0x08u) != 0) {
        /* 8c0534a0  mov #44,r0 */
        /* 8c0534a2  fmov.s @(r0,r4),fr4 */
        fr4 = rdf32(r4 + 0x2cu);
        /* 8c0534a4  mova @(0x8c053514),r0 */
        /* 8c0534a6  fmov.s @r0,fr3 */
        /* 8c0534a8  fcmp/gt fr4,fr3 */
        /* 8c0534aa  bf 0x8c0534d2 */
        if (rdf32(0x8c053514u) > fr4) {
            /* 8c0534ac  mova @(0x8c053518),r0 */
            /* 8c0534ae  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c0534b0  fmov.s @r0,fr2 */
            /* 8c0534b2  fcmp/gt fr2,fr4 */
            /* 8c0534b4  bt 0x8c0534ba */
            if (fr4 > rdf32(0x8c053518u)) {
                /* 8c0534ba  mova @(0x8c05351c),r0 */
                /* 8c0534bc  fmov fr4,fr0 */
                /* 8c0534be  fmov.s @r0,fr1 */
                /* 8c0534c0  fmul fr1,fr0 */
                /* 8c0534c2  ftrc fr0,fpul */
                fpul = (u32)sh4_ftrc((fr4 * rdf32(0x8c05351cu)));
                /* 8c0534c4  sts fpul,r3 */
                /* 8c0534c6  mov r3,r2 */
                /* 8c0534c8  shll16 r2 */
                /* 8c0534ca  shll8 r2 */
                r2 = (fpul << 16) << 8;
            } else {
                /* 8c0534b6  bra 0x8c0534cc; 8c0534b8  mov #0,r2 */
                r2 = 0x0u;
            }
            /* 8c0534cc  mov #2,r3 */
            /* 8c0534ce  mov.l r2,@r6 */
            wr32(r6, r2);
            /* 8c0534d0  mov.l r3,@r7 */
            wr32(r7, 0x2u);
        }
    }
    /* 8c0534d2  mov.l @(0x8c0534f0),r2 */
    /* 8c0534d4  tst r13,r13 */
    t = r13 == 0;
    /* 8c0534d6  mov #8,r4 */
    r4 = 0x8u;
    /* 8c0534d8  mov.w @r2,r0 */
    /* 8c0534da  extu.w r0,r0 */
    r0 = (u32)(s32)(s16)rd16(0x8c0fc3a0u) & 0xffffu;
    /* 8c0534dc  bt/s 0x8c05353c; 8c0534de  and r0,r4 */
    r4 &= r0;
    if (t) {
        /* 8c05353c  mov.l @(0x8c0535fc),r5 */
        r5 = 0x8c0fc3e8u;
        /* 8c05353e  tst r4,r4 */
        /* 8c053540  bt 0x8c053548 */
        if (r4 == 0) {
            /* 8c053548  mov.l @(0x8c053604),r0 */
            /* 8c05354a  mov.l r0,@r5 */
            wr32(r5, 0x8c074f52u);
        } else {
            /* 8c053542  mov.l @(0x8c053600),r3 */
            r3 = 0x8c075024u;
            /* 8c053544  bra 0x8c05354c; 8c053546  mov.l r3,@r5 */
            wr32(r5, r3);
        }
    } else {
        /* 8c0534e0  mov.l @(0x8c053520),r5 */
        r5 = 0x8c0fc3ecu;
        /* 8c0534e2  tst r4,r4 */
        /* 8c0534e4  bt 0x8c053528 */
        if (r4 == 0) {
            /* 8c053528  mov.l @r12,r0 */
            /* 8c05352a  mov.l @r0,r0 */
            r0 = rd32(rd32(r12));
            /* 8c05352c  tst #0x10,r0 */
            /* 8c05352e  bt 0x8c053536 */
            if ((r0 & 0x10u) == 0) {
                /* 8c053536  mov.l @(0x8c0535f8),r0 */
                r0 = 0x8c07519cu;
                /* 8c053538  bra 0x8c05354c; 8c05353a  mov.l r0,@r5 */
                wr32(r5, r0);
            } else {
                /* 8c053530  mov.l @(0x8c0535f4),r1 */
                r1 = 0x8c075036u;
                /* 8c053532  bra 0x8c05354c; 8c053534  mov.l r1,@r5 */
                wr32(r5, r1);
            }
        } else {
            /* 8c0534e6  mov.l @(0x8c053524),r3 */
            r3 = 0x8c07517eu;
            /* 8c0534e8  bra 0x8c053544; 8c0534ea  nop */
            /* 8c053544  bra 0x8c05354c; 8c053546  mov.l r3,@r5 */
            wr32(r5, r3);
        }
    }
    /* 8c05354c  mov r13,r0 */
    r0 = r13;
    /* 8c05354e  nop */
    /* 8c053550  add #4,r15 */
    r15 += 4u;
    /* 8c053552  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c053554  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c053556  rts; 8c053558  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
