#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7,
                        f32 f4, f32 f5, f32 f6, f32 f7)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}, {0u}};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    return a;
}

f32 fn_8c07b0c8(s32 param_r4)
{
    u32 r13 = (u32)param_r4;
    u32 sp = 0x8cffe000u;
    u32 frame = sp - 40u;
    u32 local0;
    u32 local1;
    u32 local2;
    u32 r12;
    u32 r11;
    u32 t;
    u32 v;
    u32 target;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr0;
    TcArgs a;

    /* prologue: push r13, r12, r11, r10, r9, r8, PR; r15 -= 12 */
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wr32(sp - 16u, sh4_r(10));
    wr32(sp - 20u, sh4_r(9));
    wr32(sp - 24u, sh4_r(8));
    wr32(sp - 28u, 0u); /* saved PR: not readable from C */

    fr3 = rdf32(r13 + 0x54u);
    wrf32(0x8c0a77a0u, fr3);
    fr3 = rdf32(r13 + 0x58u);
    wrf32(0x8c0a77a4u, fr3);
    fr6 = rdf32(0x8c0fc434u);
    fr3 = -1.0f;
    fr6 = fr6 + fr3;
    fr7 = rdf32(0x8c0fc430u);
    fr7 = fr7 + fr3;

    /* first indirect call through *0x8c110df8 */
    v = (u32)sh4_ftrc(fr6);
    fr4 = 0.0f;
    fr5 = 0.0f;
    wrf32(0x8c110dfcu, fr4);
    wrf32(0x8c110e00u, fr5);
    wrf32(0x8c110e04u, fr7);
    wrf32(0x8c110e08u, fr6);
    target = rd32(0x8c110df8u);
    a = make_args(0u, 0u, (u32)sh4_ftrc(fr7), v, fr4, fr5, fr6, fr7);
    tc_call(target, &a);

    t = rd32(r13 + 0x5cu);
    if ((t & 0x1000u) == 0u) {
        v = rd32(r13 + 0x5cu);
        wr32(frame, v);
        local0 = v;
        if ((local0 & 0x200000u) != 0u) {
            local0 = local0 ^ 1u;
            wr32(frame, local0);
        }
        if ((local0 & 0x80000u) == 0u) {
            a = make_args(0x8c0fc51cu, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            tc_call(0x8c0553fcu, &a);
        }
        fr7 = rdf32(r13 + 0x48u);
        fr6 = rdf32(r13 + 0x44u);
        fr5 = rdf32(r13 + 0x40u);
        fr4 = rdf32(r13 + 0x3cu);
        t = rd32(r13 + 0x68u);
        a = make_args(local0 & 0x80001u, t, 0u, 0u, fr4, fr5, fr6, fr7);
        tc_call(0x8c08f1f2u, &a);
    }

    local0 = rd32(r13 + 0x4u);
    wr32(frame, local0);
    local1 = rd32(r13 + 0x20u);
    wr32(frame + 4u, local1);
    local2 = 0u;
    wr32(frame + 8u, 0u);

    if ((s32)local0 > 0) {
        do {
            t = rd32(local1 + 0x18u);
            if ((t & 4u) != 0u) {
                if (r13 == rd32(0x8c1128bcu)) {
                    a = make_args(r13, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                    tc_call(0x8c076818u, &a);
                }
                fr3 = -1.0f;
                fr7 = rdf32(0x8c0fc434u);
                fr7 = fr7 + fr3;
                fr4 = rdf32(0x8c0fc430u);
                fr4 = fr4 + fr3;
                fr6 = 0.0f;
                fr5 = 0.0f;
                v = (u32)sh4_ftrc(fr7);
                wrf32(0x8c110dfcu, fr5);
                wrf32(0x8c110e00u, fr6);
                wrf32(0x8c110e04u, fr4);
                wrf32(0x8c110e08u, fr7);
                target = rd32(0x8c110df8u);
                a = make_args(0u, 0u, (u32)sh4_ftrc(fr4), v, fr4, fr5, fr6, fr7);
                tc_call(target, &a);
                a = make_args(local1, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                tc_call(0x8c078642u, &a);
            }
            local2 = local2 + 1u;
            wr32(frame + 8u, local2);
            local1 = local1 + 0x54u;
            wr32(frame + 4u, local1);
        } while ((s32)local2 < (s32)local0);
    }

    local1 = rd32(r13 + 0x20u);
    wr32(frame + 4u, local1);
    local2 = 0u;
    wr32(frame + 8u, 0u);

    if ((s32)local0 > 0) {
        do {
            t = rd32(local1 + 0x18u);
            if ((t & 4u) != 0u) {
                fr3 = -1.0f;
                fr7 = rdf32(0x8c0fc434u);
                fr7 = fr7 + fr3;
                fr6 = rdf32(0x8c0fc430u);
                fr6 = fr6 + fr3;
                fr4 = 0.0f;
                fr5 = 0.0f;
                v = (u32)sh4_ftrc(fr7);
                wrf32(0x8c110dfcu, fr4);
                wrf32(0x8c110e00u, fr5);
                wrf32(0x8c110e04u, fr6);
                wrf32(0x8c110e08u, fr7);
                target = rd32(0x8c110df8u);
                a = make_args(0u, 0u, (u32)sh4_ftrc(fr6), v, fr4, fr5, fr6, fr7);
                tc_call(target, &a);
                a = make_args(local1, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                tc_call(0x8c078f94u, &a);
            }
            local2 = local2 + 1u;
            wr32(frame + 8u, local2);
            local1 = local1 + 0x54u;
            wr32(frame + 4u, local1);
        } while ((s32)local2 < (s32)local0);
    }

    r12 = rd32(r13 + 0x20u);
    r11 = 0u;
    if ((s32)local0 > 0) {
        do {
            t = rd32(r12 + 0x18u);
            if ((t & 4u) != 0u) {
                a = make_args(r13, r12, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                tc_call(0x8c0794e8u, &a);
            }
            r11 = r11 + 1u;
            r12 = r12 + 0x54u;
        } while ((s32)r11 < (s32)local0);
    }

    t = rd32(r13 + 0x5cu);
    if ((t & 0x20000u) != 0u) {
        a = make_args(r13, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        tc_call(0x8c077ed4u, &a);
    }

    fr3 = 1.0f;
    fr0 = rdf32(r13 + 0x48u);
    fr0 = fr0 + fr3;
    return fr0;
}
