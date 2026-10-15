#include "tc_rt.h"

/* fneg only flips the sign bit: done on the raw 32-bit pattern so denormals stay untouched. */
static u32 neg_bits(u32 v)
{
    return v ^ 0x80000000u;
}

u32 fn_8c07f670(u32 param_1, u32 param_2)
{
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 r6;
    u32 f6;
    u32 f5;
    u32 f4;

    f6 = rd32(r5);          /* fmov.s @r5+,fr6 */
    r5 = r5 + 4;
    r6 = r4;                /* mov r4,r6 */
    r6 = r6 + 8;            /* add #0x8,r6 */
    f5 = rd32(r5);          /* fmov.s @r5+,fr5 */
    r5 = r5 + 4;
    f6 = neg_bits(f6);      /* fneg fr6 */
    f4 = rd32(r5);          /* fmov.s @r5,fr4 */
    f5 = neg_bits(f5);      /* fneg fr5 */
    f4 = neg_bits(f4);      /* fneg fr4 */
    wr32(r6, f4);           /* fmov.s fr4,@r6 */
    r6 = r6 - 4;            /* fmov.s fr5,@-r6 */
    wr32(r6, f5);
    wr32(r4, f6);           /* fmov.s fr6,@r4 */
    return r4;              /* rts; mov r4,r0 */
}
