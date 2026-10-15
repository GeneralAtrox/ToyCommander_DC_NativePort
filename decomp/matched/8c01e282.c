#include "tc_rt.h"

u32 fn_8c01e282(u32 param_2)
{
    /* r15 after the prologue (entry 0x8cffe000, minus 8 for the saved r13/PR, minus 12 for the locals) */
    u32 frame = 0x8cffdfec;
    TcArgs args = { { param_2, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    u32 r0_first;
    f32 fr0_value;

    /* jsr 0x8c01ca2c with r4 = param_2; r0 is stored to frame+0 */
    r0_first = tc_call(0x8c01ca2c, &args);
    wr32(frame, r0_first);

    /* jsr 0x8c01c0e8 with r4 = param_2; fr0 is stored to frame+4 */
    fr0_value = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 4, fr0_value);

    /* jsr 0x8c01c0e8 with r4 = param_2; fr0 is stored to frame+8 */
    fr0_value = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 8, fr0_value);

    /* jsr 0x8c01c0e8 with r4 = param_2; fr0 is kept in fr6 for the next call */
    fr0_value = tc_callf(0x8c01c0e8, &args);

    /* jsr 0x8c020c86: r4 = frame+0, fr4 = frame+4, fr5 = frame+8, fr6 = fr0 */
    args.r[0] = rd32(frame);
    args.fr[0] = rdf32(frame + 4);
    args.fr[1] = rdf32(frame + 8);
    args.fr[2] = fr0_value;
    (void)tc_call(0x8c020c86, &args);

    return 0;
}
