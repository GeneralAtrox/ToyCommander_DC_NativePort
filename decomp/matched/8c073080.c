#include "tc_rt.h"

void fn_8c073080(void)
{
    TcArgs a0 = {0};
    TcArgs a1 = {0};
    u32 sp = 0x8cffdfecu; /* r15 after sts.l PR,@-r15 and add #-0x10,r15 */
    u32 r0v;
    u32 target;
    u32 vA;
    u32 vB;
    u32 vC;
    u32 vD;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* jsr 0x8c06ed0c with r4 = 0x8c110e0c, r5 = sp */
    a0.r[0] = 0x8c110e0cu;
    a0.r[1] = sp;
    r0v = tc_call(0x8c06ed0cu, &a0);

    if (r0v != 0) {
        fr7 = rdf32(sp + 0xcu);
        fr6 = rdf32(sp + 0x8u);
        fr3 = fr7;
        vD = (u32)sh4_ftrc(fr3);          /* sts FPUL,r7 */
        fr4 = rdf32(sp);
        fr5 = rdf32(sp + 0x4u);

        wrf32(0x8c110dfcu, fr4);
        wrf32(0x8c110e00u, fr5);
        wrf32(0x8c110e04u, fr6);
        wrf32(0x8c110e08u, fr7);

        fr3 = rdf32(0x8c110e04u);
        vA = (u32)sh4_ftrc(fr3);          /* -> r6 */
        target = rd32(0x8c110df8u);
        fr3 = rdf32(0x8c110e00u);
        vB = (u32)sh4_ftrc(fr3);          /* -> r5 */
        fr3 = rdf32(0x8c110dfcu);
        vC = (u32)sh4_ftrc(fr3);          /* -> r4 (delay slot of jsr) */

        a1.r[0] = vC;
        a1.r[1] = vB;
        a1.r[2] = vA;
        a1.r[3] = vD;
        a1.fr[0] = fr4;
        a1.fr[1] = fr5;
        a1.fr[2] = fr6;
        a1.fr[3] = fr7;
        (void)tc_call(target, &a1);
    }
}
