#include "tc_rt.h"

void fn_8c029b68(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 sp = 0x8cffe000u;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r6 = (u32)param_3;
    u32 r7 = (u32)param_4;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;

    /* mov.l r13..r8,@-r15; sts.l PR,@-r15; add #-0x120,r15 */
    sp -= 4; wr32(sp, sh4_r(13));
    sp -= 4; wr32(sp, sh4_r(12));
    sp -= 4; wr32(sp, sh4_r(11));
    sp -= 4; wr32(sp, sh4_r(10));
    sp -= 4; wr32(sp, sh4_r(9));
    sp -= 4; wr32(sp, sh4_r(8));
    sp -= 4;
    sp -= 0x120;

    r8 = r5;
    r9 = r6;
    r12 = r7;
    r4 = (r4 << 3) + r8 - 1;
    wr32(sp, r4);
    r4 = sp + 0x118;
    r5 = rd32(r9 + 0x34);
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
        tc_call(0x8c060cb8u, &a);
    }

    r13 = rd32(sp);
    r3 = r13;
    r13 = ((r13 << 2) + r3) << 4;     /* shll2; add r3,r13; shll2; delay shll2 */
    r10 = 0x8c0c902cu;
    r2 = rd32(sp + 0x11c);
    if (r2 != 0) {
        r2 = r13 + r10;
        wr32(sp, r2);
        do {
            r4 = rd32(sp + 0x118);
            if ((rd8(r4 + 8) & 1) != 0) {
                if (r12 == 0) {
                    wr32(r4 + 4, rd32(0x8c0d2224u));
                } else {
                    wr32(r4 + 4, rd32(rd32(sp) + 8));
                }
            }
            r4 = sp + 0x118;
            r5 = 0x8c029b2eu;
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                r0 = tc_call(0x8c060cc4u, &a);
            }
        } while (r0 != 0);
    }

    /* LAB_8c029bf6 */
    r2 = 0x8c0a5a78u;
    r0 = r8 - rd32(r2) - 1;
    r1 = (r0 << 16) - r0;
    r4 = 0x8c0a6108u;
    r3 = 0x8c067c64u;
    r0 = 7;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {r0, r1, r2, r3}};
        r0 = tc_call(0x8c067c64u, &a);
    }
    r1 = rd32(r4) - r0 + 0xfe8du;
    r0 = 0x8c029d30u;
    wr32(sp, r1);
    r3 = rd32(r4);
    fr2 = rdf32(r0);
    fr3 = (f32)(s32)r3;
    fr3 = fr3 * fr2;
    r3 = (u32)sh4_ftrc(fr3);
    wr32(r4, r3);

    r5 = rd32(sp);
    r4 = r9;
    {
        TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
        tc_call(0x8c062ca0u, &a);
    }

    r1 = 0x8c0a5a78u;
    r2 = r8 - 1;
    r3 = rd32(r1);
    if (r2 == r3) {
        /* LAB_8c029c44 */
        r11 = 0x8c0d35dcu;
        r0 = r13;
        r0 = rd32(r10 + r0);
        r2 = 0x8c0d236cu;
        r0 = r0 << 2;
        r3 = rd32(r11 + r0);
        wr32(sp + 0x14, r3);
        r5 = rd32(r2) + 8;
        r4 = r9;
        {
            TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
            tc_call(0x8c028f6au, &a);
        }

        if (((s32)r12 > 2) || (r8 == 7 && (s32)r12 > 1)) {
            /* LAB_8c029c70 */
            r4 = 0x8c0cabb4u;
            r5 = rd32(sp);
            wr32(sp + 4, r4);
            r4 = rd32(r4);
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c062ca0u, &a);
            }
            r4 = rd32(sp + 4);
            r5 = rd32(0x8c0d236cu) + 8;
            r4 = rd32(r4);
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c028f6au, &a);
            }
        }

        /* LAB_8c029c88 */
        r3 = 0x8c0a5a64u;
        fr4 = 1.0f;
        fr6 = 0.0f;
        fr5 = 0.0f;
        r4 = rd32(r3);
        {
            TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6}, {0}, {0}};
            tc_call(0x8c052568u, &a);
        }
        r3 = 0xffff6600u;
        r1 = 0xffffe700u;
        wr32(sp + 4, r1);
        wr32(sp, r3);
        r8 = 1;

        if (r12 != 0) {
            /* LAB_8c029ca8 */
            r0 = 0x8c029d50u;
            sp -= 4; wr32(sp, r8);
            r2 = rd32(sp + 4);
            r6 = 1;
            r3 = 0x8c02872cu;
            r5 = 0;
            sp -= 4; wr32(sp, r2);
            fr7 = rdf32(r0);
            r0 = 0x8c029d54u;
            fr6 = rdf32(r0);
            r0 = 0x8c029d58u;
            fr5 = rdf32(r0);
            r4 = rd32(sp + 0x1c);
            r7 = rd32(sp + 0xc);
            fr4 = 1.0f;
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7}, {rd32(sp), rd32(sp + 4)}, {0}};
                tc_call(0x8c02872cu, &a);
            }
            sp += 8;

            r2 = r13 + r10;
            r3 = rd32(r2 + 0x20);
            r12 = sp + 0x18;
            if (r3 != 0) {
                /* LAB_8c029cd8 */
                r5 = sp + 8;
                r4 = r13 + r10;
                r6 = sp + 0xc;
                r7 = sp + 0x10;
                r4 = rd32(r4 + 0x20);
                {
                    TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                    tc_call(0x8c0163a4u, &a);
                }

                r2 = rd32(sp + 0x10);
                r0 = 0x184u;
                sp -= 4; wr32(sp, r2);
                r3 = rd32(sp + 0x10);
                sp -= 4; wr32(sp, r3);
                r2 = rd32(sp + 0x10);
                sp -= 4; wr32(sp, r2);
                r3 = rd32(r11 + r0);
                r2 = 0x8c09f974u;
                sp -= 4; wr32(sp, r3);
                sp -= 4; wr32(sp, r2);
                r4 = r12;
                {
                    TcArgs a = {{r4, r5, r6, r7}, {0}, {rd32(sp), rd32(sp + 4), rd32(sp + 8), rd32(sp + 12), rd32(sp + 16)}, {0}};
                    tc_call(0x8c06829cu, &a);
                }
                sp -= 4; wr32(sp, r8);

                /* LAB_8c029d6c */
                r0 = 0x8c029eb4u;
                r2 = rd32(sp + 0x18);
                r6 = 0;
                sp -= 4; wr32(sp, r2);
                r4 = r12;
                fr7 = rdf32(r0);
                r0 = 0x8c029eb8u;
                fr6 = rdf32(r0);
                r0 = 0x8c029ebcu;
                r7 = rd32(sp + 0x20);
                r5 = r6;
                fr5 = fr6;
                fr4 = rdf32(r0);
                {
                    TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7}, {rd32(sp), rd32(sp + 4)}, {0}};
                    tc_call(0x8c02872cu, &a);
                }
                sp += 0x1c;
            }

            /* LAB_8c029d8c */
            r3 = r13 + r10;
            wr32(sp + 0x14, r10);
            r2 = rd32(r3 + 0x4c);
            if (r2 != 0) {
                /* LAB_8c029d9a */
                r4 = rd32(sp + 0x14);
                r5 = sp + 8;
                r6 = sp + 0xc;
                r7 = sp + 0x10;
                r4 = r4 + r13;
                r4 = rd32(r4 + 0x4c);
                {
                    TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                    tc_call(0x8c0163a4u, &a);
                }

                r2 = rd32(sp + 0x10);
                r0 = 0x6acu;
                sp -= 4; wr32(sp, r2);
                r3 = rd32(sp + 0x10);
                sp -= 4; wr32(sp, r3);
                r2 = rd32(sp + 0x10);
                sp -= 4; wr32(sp, r2);
                r3 = rd32(r11 + r0);
                r2 = 0x8c09f974u;
                sp -= 4; wr32(sp, r3);
                sp -= 4; wr32(sp, r2);
                r4 = r12;
                {
                    TcArgs a = {{r4, r5, r6, r7}, {0}, {rd32(sp), rd32(sp + 4), rd32(sp + 8), rd32(sp + 12), rd32(sp + 16)}, {0}};
                    tc_call(0x8c06829cu, &a);
                }
                r0 = 0x8c029eb4u;
                sp -= 4; wr32(sp, r8);
                r2 = rd32(sp + 0x18);
                r4 = r12;
                r6 = 4;
                sp -= 4; wr32(sp, r2);
                r5 = 0;
                fr7 = rdf32(r0);
                r0 = 0x8c029eb8u;
                fr6 = rdf32(r0);
                r0 = 0x8c029ed0u;
                fr5 = rdf32(r0);
                r0 = 0x8c029ebcu;
                r7 = rd32(sp + 0x20);
                fr4 = rdf32(r0);
                {
                    TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7}, {rd32(sp), rd32(sp + 4)}, {0}};
                    tc_call(0x8c02872cu, &a);
                }
                sp += 0x1c;
            }

            /* LAB_8c029df2 */
            r12 = 0xfa0u;
            r6 = 0x64u;
            r5 = 0x172u;
            r7 = 0x5au;
            sp -= 4; wr32(sp, r12);
            r4 = 0x1eu;
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {rd32(sp)}, {0}};
                tc_call(0x8c0299a4u, &a);
            }

            r13 = 0x8c0cefa0u;
            r4 = r13;
            fr4 = 0.0f;
            r4 = r13 + 0x24;
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4}, {0}, {0}};
                tc_call(0x8c028528u, &a);
            }

            r5 = 0x2710u;
            r4 = r13;
            r6 = 0x7fffu;
            r7 = 0;
            fr4 = rdf32(0x8c029eb8u);
            r4 = r13 + 0x24;
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4}, {0}, {0}};
                tc_call(0x8c061180u, &a);
            }

            r2 = 0x8c0a76c4u;
            r5 = rd32(r2);
            r4 = r13;
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c05078cu, &a);
            }

            r3 = 0x8c0cf030u;
            r5 = rd32(r3) + 8;
            r4 = r13;
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c028f6au, &a);
            }

            r0 = 0x8c029eb4u;
            r3 = 0xff11429eu;
            r6 = 0;
            sp -= 4; wr32(sp, r8);
            r5 = r6;
            r7 = 0xffffe700u;
            sp -= 4; wr32(sp, r3);
            fr7 = rdf32(r0);
            r0 = 0x8c029ef0u;
            fr6 = rdf32(r0);
            r0 = 0x8c029ef4u;
            fr5 = rdf32(r0);
            r0 = 0x6dcu;
            r4 = rd32(r11 + r0);
            r0 = 0x8c029ef8u;
            fr4 = rdf32(r0);
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7}, {rd32(sp), rd32(sp + 4)}, {0}};
                tc_call(0x8c02872cu, &a);
            }

            r7 = 0x190u;
            r5 = 0x50u;
            sp -= 4; wr32(sp, r12);
            r6 = r7;
            r4 = 0x28u;
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {rd32(sp)}, {0}};
                tc_call(0x8c0299a4u, &a);
            }
            sp += 0x10;

            r0 = 0x8c029efcu;
            r6 = 0x8000u;
            r4 = r9 + 0x24;
            fr4 = rdf32(r0);
            r7 = 0;
            r5 = r12;
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4}, {0}, {0}};
                tc_call(0x8c061180u, &a);
            }
        } else {
            /* LAB_8c029e7a */
            r0 = 0x8c029eb4u;
            sp -= 4; wr32(sp, r8);
            r3 = rd32(sp + 4);
            r5 = 0;
            r6 = 1;
            sp -= 4; wr32(sp, r3);
            fr7 = rdf32(r0);
            r0 = 0x8c029f04u;
            fr6 = rdf32(r0);
            r0 = 0x8c029f08u;
            fr5 = rdf32(r0);
            r0 = 0x6a8u;
            r7 = rd32(sp + 0xc);
            r4 = rd32(r11 + r0);
            fr4 = 1.0f;
            {
                TcArgs a = {{r4, r5, r6, r7}, {fr4, fr5, fr6, fr7}, {rd32(sp), rd32(sp + 4)}, {0}};
                tc_call(0x8c02872cu, &a);
            }
            sp += 8;
        }
    } else {
        /* LAB_8c029f0c */
        r5 = 0;
        r4 = r9;
        {
            TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
            tc_call(0x8c028f6au, &a);
        }

        if (((s32)r12 > 2) || (r8 == 7 && (s32)r12 > 1)) {
            /* LAB_8c029f26 */
            r4 = 0x8c0cabb4u;
            r5 = rd32(sp);
            wr32(sp + 4, r4);
            r4 = rd32(r4);
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c062ca0u, &a);
            }
            r4 = rd32(sp + 4);
            r5 = 0;
            r4 = rd32(r4);
            {
                TcArgs a = {{r4, r5, r6, r7}, {0}, {0}, {0}};
                tc_call(0x8c028f6au, &a);
            }
        }
    }

    /* LAB_8c029f3a: add #0x120,r15; pops of PR and r8..r13 restore the saved entry values */
    sp += 0x120;
}
