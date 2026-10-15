#include "tc_rt.h"

void fn_8c076818(s32 param_4)
{
    u32 r13 = (u32)param_4;
    u32 saved_r13 = sh4_r(13);
    u32 saved_r12 = sh4_r(12);
    u32 ret;
    u32 target;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    s32 fpul;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 tmp;

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 */
    wr32(0x8cffdffcu, saved_r13);
    wr32(0x8cffdff8u, saved_r12);

    if ((s32)rd32(r13 + 0x10u) >= 0) {
        TcArgs a1 = {0};
        a1.r[0] = r13;
        a1.r[1] = rd32(r13 + 0x10u);
        ret = tc_call(0x8c077098u, &a1);
        r13 = ret;
        if (r13 != 0u) {
            fr3 = rdf32(0x8c0ad6b4u);
            fr2 = rdf32(0x8c0a77a0u);
            fr0 = rdf32(0x8c076910u);
            tmp = fr0 * fr3;
            fr2 = tmp + fr2;
            wrf32(0x8c0a77a0u, fr2);

            {
                TcArgs a2 = {0};
                a2.r[0] = 0x8c0fc51cu;
                tc_call(0x8c0553fcu, &a2);
            }

            fr4 = 1.0f;
            r4 = 0x8c0fc430u;
            fr6 = rdf32(r4 + 4u);
            fr4 = -fr4;
            fr6 = fr6 + fr4;
            fr5 = rdf32(r4);
            fr5 = fr5 + fr4;
            fr4 = 0.0f;
            fr3 = fr6;
            fpul = sh4_ftrc(fr3);
            fr7 = fr4;
            r7 = (u32)fpul;
            wrf32(0x8c110dfcu, fr7);
            wrf32(0x8c110e00u, fr7);
            wrf32(0x8c110e04u, fr5);
            wrf32(0x8c110e08u, fr6);
            fr3 = rdf32(0x8c110e04u);
            fpul = sh4_ftrc(fr3);
            target = rd32(0x8c110df8u);
            fr3 = rdf32(0x8c110e00u);
            r6 = (u32)fpul;
            fpul = sh4_ftrc(fr3);
            fr3 = rdf32(0x8c110dfcu);
            r5 = (u32)fpul;
            fpul = sh4_ftrc(fr3);
            r4 = (u32)fpul;

            {
                TcArgs a3 = {0};
                a3.r[0] = r4;
                a3.r[1] = r5;
                a3.r[2] = r6;
                a3.r[3] = r7;
                tc_call(target, &a3);
            }

            fr4 = rdf32(r13);
            fr7 = rdf32(r13 + 0xcu);
            fr6 = rdf32(r13 + 8u);
            fr5 = rdf32(r13 + 4u);
            fr8 = rdf32(0x8c07693cu);

            {
                TcArgs a4 = {0};
                a4.r[0] = 0xff000000u;
                a4.fr[0] = fr4;
                a4.fr[1] = fr5;
                a4.fr[2] = fr6;
                a4.fr[3] = fr7;
                a4.fr[4] = fr8;
                tc_call(0x8c073e28u, &a4);
            }

            fr3 = rdf32(0x8c076910u);
            fr2 = rdf32(0x8c0ad6b4u);
            fr1 = rdf32(0x8c0a77a0u);
            fr2 = fr2 * fr3;
            fr1 = fr1 - fr2;
            wrf32(0x8c0a77a0u, fr1);
        }
    }
}
