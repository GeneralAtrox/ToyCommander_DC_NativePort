#include "tc_rt.h"

void fn_8c029a04(s32 param_r4)
{
    u32 s = (u32)param_r4;
    u32 ptr = 0x8c0c903cu + s * 0x50u;
    u32 nz = 0;
    u32 cnt = 0;
    u32 k;
    u32 prod;
    u32 ret;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    u32 neg_r;
    s32 rs;
    s32 half;
    f32 c;
    f32 x;

    /* 0x8c029a14..0x8c029a62: count non-zero words in the 4-word row at ptr.
       The loop bound is r4 = 4, so it runs once. */
    do {
        for (k = 0; k < 4; k++) {
            if (rd32(ptr) != 0) {
                nz++;
            }
            ptr += 4;
        }
        cnt += 4;
    } while ((s32)cnt < 4);

    if (nz != 0) {
        /* 0x8c029a66..0x8c029a7a */
        prod = rd32(0x8c0a76c4u) * 50u;
        wr32(0x8c0a6104u, prod);
        wr32(0x8c0a6104u, prod & 0xffffu);

        /* 0x8c029a7c: jsr 8c067c64, r0 = nz (r6), r1 = 320, r2 = 0x8c0a6104, r3 = prod & 0xffff */
        TcArgs a0 = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u }, { nz, 0x140u, 0x8c0a6104u, prod & 0xffffu } };
        ret = tc_call(0x8c067c64u, &a0);

        /* 0x8c029a82..0x8c029aa8 */
        r12 = nz - 1u;
        r10 = r12 * 8000u;
        r8 = s * 0x50u + 0x8c0c902cu + 0x10u + (r12 << 2);
        rs = (s32)ret;
        half = (rs + (rs < 0 ? 1 : 0)) >> 1;
        r9 = ret * r12 + (u32)half + 0x19u;
        neg_r = 0u - ret;

        /* 0x8c029b0c: loop while r12 >= 0 */
        while ((s32)r12 >= 0) {
            /* 0x8c029ab6 */
            r13 = rd32(r8);
            if (r13 != 0) {
                /* 0x8c029abe: bsr 8c0299a4, r4=480 r5=r9 r6=100 r7=90; s0 = 4000 (pushed r11), s1 = -ret stored at 0x8c029ab4.
                   The callee reads only s0; s2..s7 are the caller's saved registers and are not modelled. */
                TcArgs a1 = { { 480u, r9, 100u, 90u }, { 0.0f }, { 4000u, neg_r }, { 0u } };
                tc_call(0x8c0299a4u, &a1);

                /* 0x8c029ac8..0x8c029ad4: jsr 8c062ca0, r4=r13 r5=[0x8c0a6104]+r10 */
                TcArgs a2 = { { r13, rd32(0x8c0a6104u) + r10 }, { 0.0f } };
                tc_call(0x8c062ca0u, &a2);

                /* 0x8c029ad8..0x8c029ade: jsr 8c028528, r4=r13+0x24, fr4=0.0 */
                TcArgs a3 = { { r13 + 0x24u }, { 0.0f } };
                tc_call(0x8c028528u, &a3);

                /* 0x8c029ae0..0x8c029af0: jsr 8c061180, fr4=[0x8c029b58], r4=r13+0x24, r5=r11=4000, r6=0, r7=0 */
                TcArgs a4 = { { r13 + 0x24u, 4000u, 0u, 0u }, { rdf32(0x8c029b58u) } };
                tc_call(0x8c061180u, &a4);

                /* 0x8c029af2..0x8c029afa: fmov fr3,@(0x24,r13) */
                wrf32(r13 + 0x24u, rdf32(0x8c0a6100u));

                /* 0x8c029afc: bsr 8c028f6a, r4=r13 r5=0 */
                TcArgs a5 = { { r13, 0u }, { 0.0f } };
                tc_call(0x8c028f6au, &a5);
            }
            /* 0x8c029b00..0x8c029b0a */
            r8 -= 4u;
            r12 -= 1u;
            r9 += neg_r;
            r10 -= 8000u;
        }

        /* 0x8c029b10..0x8c029b1a: [0x8c0a6100] *= [0x8c029b64] */
        c = rdf32(0x8c029b64u);
        x = rdf32(0x8c0a6100u);
        x = x * c;
        wrf32(0x8c0a6100u, x);
    }
    /* 0x8c029b1c: epilogue */
}
