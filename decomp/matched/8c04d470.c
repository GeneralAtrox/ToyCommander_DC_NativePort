#include "tc_rt.h"

void fn_8c04d470(s32 param_1)
{
    /* The original's bsr 0x8c04d470 is a native recursion: it is not a call event, and the nested
     * activation's calls follow directly. Here the recursion is an explicit stack of suspended loops.
     * Each activation's frame is 280 bytes: six pushes (-24) and add #-256. */
    u32 st_r12[256];
    s32 st_r11[256];
    u32 st_r4[256];
    u32 depth = 0;
    u32 sp = 0x8cffdee8u;
    u32 r13 = (u32)param_1;
    u32 r4 = 0;
    u32 r10;
    u32 r12 = 0;
    u32 ret;
    s32 r11 = 0;
    s32 r5;
    u32 flags;
    int resume = 0;

    for (;;) {
        if (!resume) {
            {
                TcArgs a = {0};
                a.r[0] = r13;
                r10 = tc_call(0x8c04d39cu, &a);
            }
            if (r10 == 0) {
                goto leave;
            }

            r12 = rd32(r10 + 4u) + 0x10u;
            {
                TcArgs a = {0};
                a.r[0] = r13;
                ret = tc_call(0x8c068320u, &a);
            }
            r4 = ret - 1u;
            r5 = (s32)(s8)rd8(r13 + r4);
            if (r5 != 0x5c && r5 != 0x3a && r5 != 0x2f) {
                wr8(r13 + r4 + 1u, (u8)0x5c);
                wr8(r13 + r4 + 2u, (u8)0);
            }

            r11 = (s32)rd32(rd32(r10 + 4u));
            if (r11 <= 0) {
                goto leave;
            }
        } else {
            resume = 0;
            r11 -= 1;
            r12 += 0x2cu;
            if (r11 <= 0) {
                goto leave;
            }
        }

        flags = rd8(r12 + 8u);
        if ((flags & 2u) != 0) {
            {
                TcArgs a = {0};
                a.r[0] = r4;
                a.rlo[0] = sp;
                a.rlo[1] = r13;
                tc_call(0x8c067e88u, &a);
            }
            r4 = sp;
            {
                TcArgs a = {0};
                a.r[0] = r4;
                a.r[1] = r12 + 10u;
                tc_call(0x8c0682e4u, &a);
            }
            /* bsr 0x8c04d470: suspend this loop and start the nested activation, with r4 = r15. */
            r4 = sp;
            st_r12[depth] = r12;
            st_r11[depth] = r11;
            st_r4[depth] = r4;
            depth += 1;
            r13 = sp;
            sp -= 280u;
            continue;
        }
        resume = 1;
        continue;

leave:
        if (depth == 0) {
            return;
        }
        /* rts of the nested activation: resume the parent loop after its bsr. */
        depth -= 1;
        r12 = st_r12[depth];
        r11 = st_r11[depth];
        r4 = st_r4[depth];
        sp += 280u;
        r13 = (depth == 0) ? (u32)param_1 : sp + 280u;
        resume = 1;
    }
}
