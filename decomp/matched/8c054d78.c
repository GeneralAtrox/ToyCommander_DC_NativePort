#include "tc_rt.h"

void fn_8c054d78(void)
{
    TcArgs args = {0};
    u32 r3;

    r3 = rd32(0x8c0a77f8u);
    if (r3 == 0) {
        return;
    }
    r3 = rd32(0x8c0a77fcu);
    if (r3 != 0) {
        return;
    }
    args.fr[2] = rdf32(0x8c054decu);  /* fr6 */
    args.fr[1] = rdf32(0x8c0a7808u);  /* fr5 */
    args.r[0] = 0x8c0fc490u;          /* r4 */
    args.fr[0] = rdf32(0x8c0a7804u);  /* fr4 */
    (void)tc_call(0x8c074dcau, &args); /* jmp @r1: tail call */
}
