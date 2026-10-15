#include "tc_rt.h"

/* Copies the 10-byte "   ---   " pattern from the image at 0x8c09f9f4 to dst. */
static void copy_pattern(u32 dst)
{
    u32 j;

    for (j = 0; j < 10; j++) {
        wr8(dst + j, rd8(0x8c09f9f4u + j));
    }
}

/* Calls 0x8c06829c. The original pushes s1 then r10 below sp before its jsr. */
static void call_829c(u32 sp, u32 r4, u32 s1)
{
    TcArgs a = {0};

    wr32(sp - 4u, s1);
    wr32(sp - 8u, 0x8c09f960u);
    a.r[0] = r4;
    a.s[0] = 0x8c09f960u;
    a.s[1] = s1;
    (void)tc_call(0x8c06829cu, &a);
}

/* Calls 0x8c02c4c8 with register and float arguments only. */
static void call_c4c8(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    (void)tc_call(0x8c02c4c8u, &a);
}

void fn_8c02d368(void)
{
    TcArgs a = {0};
    u32 frame = 0x8cffe000u - 28u - 448u; /* r15 after the prologue */
    u32 out = frame + 360u;               /* r9 */
    u32 r13;
    u32 r5v;
    u32 i = 1u;
    u32 k;
    u32 k2;
    u32 r8;
    u32 p;
    u32 end;

    /* Call 0x8c028f9a. */
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.fr[0] = rdf32(0x8c02d4b8u);
    (void)tc_call(0x8c028f9a, &a);

    /* Loop over i = 1..8 while bit (i-1) of the u16 at 0x8c0a5a5c is set. */
    for (;;) {
        if ((rd16(0x8c0a5a5cu) & (1u << (i - 1u))) == 0u) {
            break;
        }
        p = rd32(0x8c0cbe48u + 20u * i);
        wr32(out + 4u * (i - 1u), rd32(0x8c0d35dcu + 4u * p));
        i = i + 1u;
        if (i >= 9u) {
            break;
        }
    }

    call_c4c8(0x8c0a5ad0u, i - 1u, out, 0u,
              rdf32(0x8c02d4d8u), rdf32(0x8c02d4d4u), rdf32(0x8c02d4ccu));

    wr32(frame, out);
    wr32(out, rd32(0x8c0d35dcu + 1656u));
    wr32(frame + 4u, out + 4u);
    wr32(out + 4u, rd32(0x8c0d35dcu + 1660u));
    wr32(out + 8u, rd32(0x8c0d35dcu + 1664u));

    call_c4c8(0x8c0a5accu, 3u, out, 1u,
              rdf32(0x8c02d4d8u), rdf32(0x8c02d4e0u), rdf32(0x8c02d4ccu));

    p = rd32(frame);
    wr32(p, rd32(0x8c0d35dcu + 1676u));
    p = rd32(frame + 4u);
    wr32(p, rd32(0x8c0d35dcu + 1672u));

    call_c4c8(0x8c0a5ac8u, 2u, out, 2u,
              rdf32(0x8c02d4d8u), rdf32(0x8c02d4e8u), rdf32(0x8c02d4ccu));

    r13 = frame + 8u;

    if (rd32(0x8c0a5accu) == 1u) {
        for (k = 0; k < 4; k++) {
            if (k == 0) {
                copy_pattern(r13);
            } else {
                call_829c(frame, r13 + 16u * k, 30u * k);
            }
        }
        call_829c(frame, r13 + 64u, 120u);

        k2 = 180u;
        r8 = r13 + 80u;
        do {
            call_829c(frame, r8, k2);
            k2 += 60u;
            r8 += 16u;
        } while (k2 < 1200u);
    } else {
        for (k = 0; k < 8; k++) {
            if (k == 0) {
                copy_pattern(r13);
            } else {
                call_829c(frame, r13 + 16u * k, k);
            }
        }
        for (k = 8; k < 11; k++) {
            call_829c(frame, r13 + 16u * k, k);
        }

        r8 = r13 + 176u;
        k = 15u;
        do {
            call_829c(frame, r8, k);
            k2 = k + 5u;
            r8 += 16u;
            call_829c(frame - 8u, r8, k2);
            k = k2 + 5u;
            r8 += 16u;
        } while (k < 35u);

        r8 = r13 + 240u;
        k = 40u;
        do {
            call_829c(frame, r8, k);
            k += 10u;
            r8 += 16u;
        } while (k < 110u);
    }

    /* Fill the 22-word pointer table at out with pairs (r5, r5 + 16). */
    p = rd32(frame);
    end = out + 88u;
    if (p < end) {
        r5v = r13;
        do {
            wr32(p, r5v);
            p += 4u;
            r5v += 16u;
            wr32(p, r5v);
            p += 4u;
            r5v += 16u;
        } while (p < end);
    }

    call_c4c8(0x8c0a60e8u, 22u, out, 3u,
              rdf32(0x8c02d974u), rdf32(0x8c02d970u), rdf32(0x8c02d968u));
}
